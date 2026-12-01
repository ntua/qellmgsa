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


def _classify_errors(errors, namespace_names: set[str], type_namespaces: dict[str, set[str]],
                     namespace_at_line) -> tuple[list, list, set[str]]:
    """Split errors into cross-namespace structural, same-namespace structural and missing includes.

    An error is structural when it leaves a name unresolved and that name is
    declared in the header itself. It is cross-namespace when the name is
    another namespace, or a type declared in a namespace other than the one in
    which the error occurs.
    """
    cross, local, missing_includes = [], [], set()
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
        if (names & namespace_names) - where_parts:
            cross.append(diag)
            continue
        known = [name for name in names if name in type_namespaces]
        if not known:
            continue  # the unresolved name is not declared in this header (std, sql, ...)
        targets = set().union(*(type_namespaces[name] for name in known))
        if targets - {where}:
            cross.append(diag)
        else:
            local.append(diag)
    return cross, local, missing_includes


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


def extract_file(path: str, extra_args: tuple[str, ...] = ()) -> dict:
    """Analyse one header file and return its dependency graph as plain data."""
    main = os.path.realpath(path)
    prelude = [flag for header in STD_PRELUDE for flag in ("-include", header)]
    args = ["-x", "c++", "-std=c++17", *system_include_args(), *prelude, *extra_args]
    tu = ci.Index.create().parse(main, args=args)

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
                pass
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
    def namespace_at_line(line: int) -> str:
        spans = [(end - start, path) for start, end, path in namespace_extents if start <= line <= end]
        return min(spans)[1] if spans else GLOBAL_NS

    cross, local, missing_includes = _classify_errors(errors, namespace_names, type_namespaces, namespace_at_line)
    structural = cross + local
    namespaces = sorted(declared_namespaces | {e["src"] for e in namespace_edges} | {e["dst"] for e in namespace_edges})

    return {
        "parse": {
            "errors": len(errors),
            "structural_errors": len(structural),
            "cross_namespace_errors": len(cross),
            "same_namespace_errors": len(local),
            "warnings": len(diagnostics) - len(errors),
            "missing_includes": sorted(missing_includes),
            "messages": [f"{d.location.line}:{d.location.column}: {d.spelling}" for d in errors[:10]],
            "structural_messages": [f"{d.location.line}:{d.location.column}: {d.spelling}" for d in structural[:10]],
        },
        "classes": sorted(classes.values(), key=lambda c: c["name"]),
        "namespaces": namespaces,
        "class_edges": class_edges,
        "namespace_edges": namespace_edges,
    }
