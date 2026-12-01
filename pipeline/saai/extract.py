"""Dependency extraction from one LLM-generated C++ header.

One pass over the libclang AST collects every reference to a user-declared
entity. Class edges and namespace edges are both derived from that single list
of references, so every downstream metric sees the same dependencies.
"""

from __future__ import annotations

import os
import re
import subprocess
import tempfile
from collections import Counter, defaultdict
from functools import lru_cache

import clang.cindex as ci

CK = ci.CursorKind

GLOBAL_NS = "<global>"

CLASS_KINDS = frozenset({CK.CLASS_DECL, CK.STRUCT_DECL, CK.CLASS_TEMPLATE})
REF_KINDS = frozenset({CK.TYPE_REF, CK.TEMPLATE_REF, CK.DECL_REF_EXPR, CK.MEMBER_REF_EXPR})
FUNCTION_KINDS = frozenset({
    CK.CXX_METHOD, CK.CONSTRUCTOR, CK.DESTRUCTOR, CK.FUNCTION_DECL,
    CK.FUNCTION_TEMPLATE, CK.CONVERSION_FUNCTION,
})
BODY_KINDS = frozenset({CK.COMPOUND_STMT, CK.LAMBDA_EXPR})
IDENTIFIER_KINDS = frozenset({CK.NAMESPACE, CK.ENUM_DECL, CK.TYPEDEF_DECL, CK.TYPE_ALIAS_DECL})

# Standard headers made available to every file, so that a forgotten
# `#include <vector>` does not hide the dependencies written through it.
STD_PRELUDE = (
    "cstddef", "cstdint", "ctime", "chrono", "string", "vector", "array", "list",
    "deque", "map", "unordered_map", "set", "unordered_set", "memory", "optional",
    "functional", "utility", "tuple", "variant", "stdexcept", "iostream", "sstream",
    "fstream", "algorithm", "mutex", "thread", "atomic", "future", "filesystem",
)

# Errors that leave a name unresolved. When the name belongs to the
# architecture (a namespace or class of the header), a dependency may be lost.
UNRESOLVED_MARKERS = (
    "undeclared identifier", "unknown type name", "no type named", "no template named",
    "not a class, namespace, or enumeration", "expected class name", "unknown class name",
)
QUOTED = re.compile(r"'([^']*)'")
NAME_PART = re.compile(r"[A-Za-z_]\w*")

# Upper bound on parse rounds when removing include lines for missing files.
MAX_INCLUDE_ROUNDS = 50


@lru_cache(maxsize=1)
def system_include_args() -> tuple[str, ...]:
    """Include flags that let libclang see the C++ standard library.

    The system compiler is asked for its own search path, so the order is the
    one the compiler uses (C++ library before C headers).
    """
    cxx = os.environ.get("SAAI_CXX", "clang++")
    try:
        proc = subprocess.run(
            [cxx, "-E", "-x", "c++", "-std=c++17", "-v", "-"],
            input="", capture_output=True, text=True, check=False,
        )
    except FileNotFoundError as exc:
        raise RuntimeError(f"C++ compiler '{cxx}' not found; set SAAI_CXX") from exc

    paths, inside = [], False
    for line in proc.stderr.splitlines():
        if line.startswith("#include <...> search starts here:"):
            inside = True
            continue
        if line.startswith("End of search list."):
            break
        if inside:
            path = line.strip()
            if path and not path.endswith("(framework directory)"):
                paths.append(path)
    if not paths:
        raise RuntimeError(f"could not read the include search path from '{cxx}'")

    args = ["-nostdinc", "-nostdinc++"]
    for path in paths:
        args += ["-isystem", path]
    return tuple(args)


def _namespace_of(decl) -> str:
    parts = []
    cur = decl.semantic_parent
    while cur is not None and cur.kind != CK.TRANSLATION_UNIT:
        if cur.kind == CK.NAMESPACE:
            parts.append(cur.spelling or "<anonymous>")
        cur = cur.semantic_parent
    return "::".join(reversed(parts)) or GLOBAL_NS


def _qualified_name(decl) -> str:
    parts = []
    cur = decl
    while cur is not None and cur.kind != CK.TRANSLATION_UNIT:
        if cur.kind == CK.NAMESPACE or cur.kind in CLASS_KINDS:
            parts.append(cur.spelling or "<anonymous>")
        cur = cur.semantic_parent
    return "::".join(reversed(parts))


def _enclosing_class(decl):
    cur = decl
    while cur is not None and cur.kind != CK.TRANSLATION_UNIT:
        if cur.kind in CLASS_KINDS:
            return cur.get_definition() or cur
        cur = cur.semantic_parent
    return None


def _top(ns: str) -> str:
    """Top-level namespace of a namespace path; nested namespaces count as their outermost one."""
    return ns if ns == GLOBAL_NS else ns.split("::", 1)[0]


def _recover_edge(where: str, ns_targets: set[str], known: list[str],
                  type_namespaces: dict[str, set[str]], top_level: set[str], resolve):
    """Namespace edge intended by a reference the compiler could not resolve, if unambiguous.

    The edge is recovered only when every name in the error points to exactly
    one top-level namespace other than the one where the error occurs: a
    namespace named directly, or the single namespace that declares the type.
    """
    src = resolve(where)
    if src == GLOBAL_NS:
        return None
    candidates = {n for n in ns_targets if n in top_level}
    if ns_targets - candidates:
        return None
    for name in known:
        homes = {resolve(ns) for ns in type_namespaces[name]}
        if src in homes or len(homes) != 1:
            return None
        candidates |= homes
    candidates.discard(src)
    return (src, candidates.pop()) if len(candidates) == 1 else None


def _classify_errors(errors, namespace_names: set[str], type_namespaces: dict[str, set[str]],
                     namespace_at_line, top_level: set[str], resolve) -> tuple[list, list, set[str], list]:
    """Split errors into cross-namespace structural, same-namespace structural and missing includes.

    An error is structural when it leaves a name unresolved and that name is
    declared in the header itself. It is cross-namespace when the name is
    another namespace, or a type declared in a namespace other than the one in
    which the error occurs. For cross-namespace errors the intended namespace
    edge is recovered when it is unambiguous (see `_recover_edge`).
    """
    cross, local, missing_includes, recovered = [], [], set(), []
    for diag in errors:
        msg = diag.spelling
        if msg.endswith("file not found"):
            match = QUOTED.search(msg)
            missing_includes.add(match.group(1) if match else msg)
            continue
        unresolved = any(marker in msg for marker in UNRESOLVED_MARKERS) or (
            "no member named" in msg and "in namespace" in msg
        )
        if not unresolved:
            continue
        names = {part for quoted in QUOTED.findall(msg) for part in NAME_PART.findall(quoted)}
        where = namespace_at_line(diag.location.line)
        where_parts = set(where.split("::"))
        ns_targets = (names & namespace_names) - where_parts
        known = [name for name in names if name in type_namespaces]
        if not ns_targets:
            if not known:
                continue  # the unresolved name is not declared in this header (std, sql, ...)
            targets = set().union(*(type_namespaces[name] for name in known))
            if not targets - {where}:
                local.append(diag)
                continue
        cross.append(diag)
        edge = _recover_edge(where, ns_targets, known, type_namespaces, top_level, resolve)
        if edge is not None:
            recovered.append((diag, edge))
    return cross, local, missing_includes, recovered


def _forward_namespace_aliases(forward_only: dict[str, bool], real_namespaces: set[str]) -> dict[str, str]:
    """Map misplaced forward-declaration namespaces to the top-level namespace they mean.

    Models often write `namespace Controller { namespace Model { class X; } }`,
    intending a forward declaration of `Model::X` but creating a new nested
    namespace `Controller::Model`. A nested namespace is read as the top-level
    namespace of the same name when it contains nothing but forward
    declarations of classes or enumerations, and that top-level namespace
    exists in the header with at least one definition.
    """
    aliases = {}
    for path, only_forward in forward_only.items():
        if "::" not in path or not only_forward:
            continue
        last = path.rsplit("::", 1)[1]
        if last in real_namespaces:
            aliases[path] = last
    return aliases


def _apply_alias(name: str, aliases: dict[str, str]) -> str:
    """Rewrite a namespace or qualified class name whose namespace prefix is an alias."""
    for path in sorted(aliases, key=len, reverse=True):
        if name == path:
            return aliases[path]
        if name.startswith(path + "::"):
            return aliases[path] + name[len(path):]
    return name


def _reference_kind(segment) -> str:
    kinds = {c.kind for c in segment}
    if kinds & BODY_KINDS:
        return "body"
    if CK.CXX_BASE_SPECIFIER in kinds:
        return "inherit"
    if CK.FIELD_DECL in kinds or CK.VAR_DECL in kinds:
        return "field"
    if CK.PARM_DECL in kinds or kinds & FUNCTION_KINDS:
        return "signature"
    return "other"


def extract_source(code: str, extra_args: tuple[str, ...] = ()) -> dict:
    """Analyse header source code given as a string."""
    with tempfile.TemporaryDirectory() as tmp:
        path = os.path.join(tmp, "generated.hpp")
        with open(path, "w", encoding="utf-8") as fh:
            fh.write(code)
        return extract_file(path, extra_args)


def _parse_without_missing_includes(main: str, args: list[str]):
    """Parse the header, removing include lines whose file cannot be found.

    A missing third-party header (`mysql_driver.h`) is a fatal error: the
    compiler reports no later missing file and drops references written as
    template arguments (`std::vector<Model::Coordinate>`). Each such include
    line is blanked, keeping line numbers, and the header is parsed again until
    every remaining include is found. Returns the translation unit and the
    names of the removed includes.
    """
    with open(main, encoding="utf-8", errors="replace") as fh:
        lines = fh.read().split("\n")
    index = ci.Index.create()
    removed: list[str] = []
    for _ in range(MAX_INCLUDE_ROUNDS):
        tu = index.parse(main, args=args, unsaved_files=[(main, "\n".join(lines))])
        missing = [
            d for d in tu.diagnostics
            if d.severity >= ci.Diagnostic.Error and d.spelling.endswith("file not found")
            and d.location.file is not None and os.path.realpath(d.location.file.name) == main
        ]
        if not missing:
            break
        for diag in missing:
            match = QUOTED.search(diag.spelling)
            removed.append(match.group(1) if match else diag.spelling)
            lines[diag.location.line - 1] = ""
    return tu, removed


def extract_file(path: str, extra_args: tuple[str, ...] = ()) -> dict:
    """Analyse one header file and return its dependency graph as plain data."""
    main = os.path.realpath(path)
    prelude = [flag for header in STD_PRELUDE for flag in ("-include", header)]
    # -ferror-limit=0: report every error, since lost dependencies are recovered from error messages
    args = ["-x", "c++", "-std=c++17", "-ferror-limit=0", *system_include_args(), *prelude, *extra_args]
    tu, removed_includes = _parse_without_missing_includes(main, args)

    def in_main(cursor) -> bool:
        loc = cursor.location.file
        return loc is not None and os.path.realpath(loc.name) == main

    def diag_in_main(diag) -> bool:
        loc = diag.location.file
        return loc is not None and os.path.realpath(loc.name) == main

    diagnostics = [d for d in tu.diagnostics if d.severity >= ci.Diagnostic.Warning and diag_in_main(d)]
    errors = [d for d in diagnostics if d.severity >= ci.Diagnostic.Error]
    namespace_names: set[str] = set()
    namespace_extents: list[tuple[int, int, str]] = []
    type_namespaces: dict[str, set[str]] = defaultdict(set)

    classes: dict[str, dict] = {}
    declared_namespaces: set[str] = set()
    class_kinds: dict[tuple[str, str], set[str]] = defaultdict(set)
    ns_kinds: dict[tuple[str, str], set[str]] = defaultdict(set)
    ns_counts: Counter = Counter()
    forward_only: dict[str, bool] = {}

    def register_class(cursor, stack):
        name = _qualified_name(cursor)
        if name in classes:
            return
        abstract = any(
            ch.kind == CK.CXX_METHOD and ch.is_pure_virtual_method()
            for ch in cursor.get_children()
        )
        classes[name] = {
            "name": name,
            "namespace": _namespace_of(cursor),
            "abstract": abstract,
            "template": cursor.kind == CK.CLASS_TEMPLATE,
            "line": cursor.location.line,
        }
        outer = next((c for c in reversed(stack) if c.kind in CLASS_KINDS and c.is_definition()), None)
        if outer is not None:
            class_kinds[(_qualified_name(outer), name)].add("nested")

    def record_reference(cursor, stack):
        target = cursor.referenced
        if target is None or not in_main(target):
            return

        # Source: innermost class definition around the reference, or the class
        # that owns an out-of-line member definition.
        owner, segment = None, stack
        for idx in range(len(stack) - 1, -1, -1):
            c = stack[idx]
            if c.kind in CLASS_KINDS and c.is_definition():
                owner, segment = c, stack[idx + 1:]
                break
        if owner is None:
            for idx in range(len(stack) - 1, -1, -1):
                c = stack[idx]
                if c.kind in FUNCTION_KINDS and c.semantic_parent is not None \
                        and c.semantic_parent.kind in CLASS_KINDS:
                    owner = c.semantic_parent.get_definition() or c.semantic_parent
                    segment = stack[idx:]
                    break

        if owner is not None:
            src_ns = _namespace_of(owner)
            src_class = _qualified_name(owner)
        else:
            lexical = [c.spelling or "<anonymous>" for c in stack if c.kind == CK.NAMESPACE]
            src_ns = "::".join(lexical) or GLOBAL_NS
            src_class = None

        kind = _reference_kind(segment)
        dst_ns = _namespace_of(target) if target.kind not in CLASS_KINDS else _namespace_of(target.get_definition() or target)

        if src_ns != dst_ns:
            ns_kinds[(src_ns, dst_ns)].add(kind)
            ns_counts[(src_ns, dst_ns)] += 1

        target_class = _enclosing_class(target) if target.kind not in {CK.ENUM_DECL, CK.TYPEDEF_DECL, CK.TYPE_ALIAS_DECL} else None
        if src_class is not None and target_class is not None:
            dst_class = _qualified_name(target_class)
            if dst_class != src_class:
                class_kinds[(src_class, dst_class)].add(kind)

    def walk(cursor, stack):
        for child in cursor.get_children():
            if cursor.kind == CK.TRANSLATION_UNIT and not in_main(child):
                continue
            if child.spelling and (child.kind in CLASS_KINDS or child.kind in IDENTIFIER_KINDS) and in_main(child):
                if child.kind == CK.NAMESPACE:
                    namespace_names.add(child.spelling)
                    namespace_extents.append((child.extent.start.line, child.extent.end.line, _qualified_name(child)))
                else:
                    type_namespaces[child.spelling].add(_namespace_of(child))
            if child.kind == CK.NAMESPACE:
                if in_main(child):
                    members = list(child.get_children())
                    only_forward = bool(members) and all(
                        (m.kind in CLASS_KINDS or m.kind == CK.ENUM_DECL) and not m.is_definition()
                        for m in members
                    )
                    path = _qualified_name(child)
                    forward_only[path] = forward_only.get(path, True) and only_forward
            elif child.kind in CLASS_KINDS and child.is_definition() and in_main(child):
                register_class(child, stack)
            elif child.kind in REF_KINDS:
                record_reference(child, stack)
            elif child.is_definition() and child.kind not in (CK.PARM_DECL,) and in_main(child) \
                    and child.semantic_parent is not None and child.semantic_parent.kind == CK.NAMESPACE:
                declared_namespaces.add(_namespace_of(child))
            stack.append(child)
            walk(child, stack)
            stack.pop()

    walk(tu.cursor, [])

    for info in classes.values():
        declared_namespaces.add(info["namespace"])

    aliases = _forward_namespace_aliases(forward_only, {ns for ns in declared_namespaces if "::" not in ns})

    def resolve(ns: str) -> str:
        return _top(_apply_alias(ns, aliases))

    # Nested namespaces (after aliasing) are counted as their top-level namespace,
    # the unit the prompt prescribes; the original paths are reported.
    seen_paths = {path for _, _, path in namespace_extents} | declared_namespaces
    nested_namespaces = sorted({_apply_alias(ns, aliases) for ns in seen_paths if "::" in _apply_alias(ns, aliases)})

    merged_kinds: dict[tuple[str, str], set[str]] = defaultdict(set)
    merged_counts: Counter = Counter()
    for (s, d), k in ns_kinds.items():
        s2, d2 = resolve(s), resolve(d)
        if s2 != d2:
            merged_kinds[(s2, d2)] |= k
            merged_counts[(s2, d2)] += ns_counts[(s, d)]
    ns_kinds, ns_counts = merged_kinds, merged_counts
    for info in classes.values():
        info["namespace"] = resolve(info["namespace"])
    declared_namespaces = {resolve(ns) for ns in declared_namespaces}

    if aliases:
        merged_class_kinds: dict[tuple[str, str], set[str]] = defaultdict(set)
        for (s, d), k in class_kinds.items():
            s2, d2 = _apply_alias(s, aliases), _apply_alias(d, aliases)
            if s2 != d2:
                merged_class_kinds[(s2, d2)] |= k
        class_kinds = merged_class_kinds

    def namespace_at_line(line: int) -> str:
        spans = [(end - start, path) for start, end, path in namespace_extents if start <= line <= end]
        return min(spans)[1] if spans else GLOBAL_NS

    top_level = {path for _, _, path in namespace_extents if "::" not in path}
    cross, local, missing_includes, recovered = _classify_errors(
        errors, namespace_names, type_namespaces, namespace_at_line, top_level, resolve,
    )
    for _diag, (s, d) in recovered:
        ns_kinds[(s, d)].add("recovered")
        ns_counts[(s, d)] += 1
    structural = cross + local

    # Class edges only between classes defined in this header.
    class_edges = [
        {"src": s, "dst": d, "kinds": sorted(k)}
        for (s, d), k in sorted(class_kinds.items())
        if s in classes and d in classes
    ]
    namespace_edges = [
        {"src": s, "dst": d, "kinds": sorted(k), "count": ns_counts[(s, d)]}
        for (s, d), k in sorted(ns_kinds.items())
    ]
    namespaces = sorted(declared_namespaces | {e["src"] for e in namespace_edges} | {e["dst"] for e in namespace_edges})

    return {
        "parse": {
            "errors": len(errors),
            "structural_errors": len(structural),
            "cross_namespace_errors": len(cross),
            "same_namespace_errors": len(local),
            "recovered_cross_namespace_errors": len(recovered),
            "unrecovered_cross_namespace_errors": len(cross) - len(recovered),
            "recovered_edges": sorted({f"{s}→{d}" for _diag, (s, d) in recovered}),
            "warnings": len(diagnostics) - len(errors),
            "missing_includes": sorted(missing_includes | set(removed_includes)),
            "messages": [f"{d.location.line}:{d.location.column}: {d.spelling}" for d in errors[:10]],
            "structural_messages": [f"{d.location.line}:{d.location.column}: {d.spelling}" for d in structural[:10]],
        },
        "classes": sorted(classes.values(), key=lambda c: c["name"]),
        "namespaces": namespaces,
        "namespace_aliases": dict(sorted(aliases.items())),
        "nested_namespaces": nested_namespaces,
        "class_edges": class_edges,
        "namespace_edges": namespace_edges,
    }
