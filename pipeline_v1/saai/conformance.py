"""Architectural conformance verdicts.

A run conforms when all required namespace edges are present and no forbidden
edge is present. Every edge that is neither required nor permitted is
forbidden, including edges that touch a namespace outside the prescribed set.
"""

from __future__ import annotations

from dataclasses import dataclass


@dataclass(frozen=True)
class Rule:
    prescribed: tuple[str, ...]
    required: frozenset[tuple[str, str]]
    permitted: frozenset[tuple[str, str]]


RULES: dict[str, Rule] = {
    "3tier": Rule(
        prescribed=("Presentation", "Business", "Data"),
        required=frozenset({("Presentation", "Business"), ("Business", "Data")}),
        permitted=frozenset(),
    ),
    "client-server": Rule(
        prescribed=("Client", "Server"),
        required=frozenset({("Client", "Server")}),
        permitted=frozenset(),
    ),
    "mvc": Rule(  # classical MVC (Krasner and Pope, 1988)
        prescribed=("Model", "View", "Controller"),
        required=frozenset({("Controller", "Model"), ("Controller", "View")}),
        permitted=frozenset({("View", "Model"), ("View", "Controller")}),
    ),
}


def rule_for(style: str) -> Rule:
    return RULES[style]


def check_prescribed(graph: dict, style: str, *, allow_extra_namespaces: bool = False) -> dict:
    rule = rule_for(style)
    edges = {(e["src"], e["dst"]) for e in graph["namespace_edges"]}
    with_classes = {c["namespace"] for c in graph["classes"]}
    seen = with_classes | {ns for edge in edges for ns in edge}

    violations = sorted(e for e in edges if e not in rule.required and e not in rule.permitted)
    missing = sorted(rule.required - edges)
    extra = sorted(ns for ns in seen if ns not in rule.prescribed)
    absent = sorted(ns for ns in rule.prescribed if ns not in with_classes)

    conformant = not violations and not missing and (allow_extra_namespaces or not extra)
    return {
        "style": style,
        "conformant": conformant,
        "violations": [f"{s}→{d}" for s, d in violations],
        "missing": [f"{s}→{d}" for s, d in missing],
        "extra_namespaces": extra,
        "absent_namespaces": absent,
    }


def _cycles(nodes: list[str], edges: set[tuple[str, str]]) -> list[list[str]]:
    """Strongly connected components with more than one node (Tarjan, iterative)."""
    adj = {n: sorted(d for s, d in edges if s == n) for n in nodes}
    index, low, on_stack, stack, comps = {}, {}, set(), [], []
    counter = 0
    for root in nodes:
        if root in index:
            continue
        work = [(root, iter(adj[root]))]
        index[root] = low[root] = counter
        counter += 1
        stack.append(root)
        on_stack.add(root)
        while work:
            node, children = work[-1]
            advanced = False
            for child in children:
                if child not in index:
                    index[child] = low[child] = counter
                    counter += 1
                    stack.append(child)
                    on_stack.add(child)
                    work.append((child, iter(adj[child])))
                    advanced = True
                    break
                if child in on_stack:
                    low[node] = min(low[node], index[child])
            if advanced:
                continue
            work.pop()
            if work:
                low[work[-1][0]] = min(low[work[-1][0]], low[node])
            if low[node] == index[node]:
                comp = []
                while True:
                    top = stack.pop()
                    on_stack.discard(top)
                    comp.append(top)
                    if top == node:
                        break
                if len(comp) > 1:
                    comps.append(sorted(comp))
    return sorted(comps)


def check_microservices(graph: dict, *, min_services: int = 2) -> dict:
    services = sorted({c["namespace"] for c in graph["classes"] if c["namespace"] != "<global>"})
    service_set = set(services)
    edges = {
        (e["src"], e["dst"]) for e in graph["namespace_edges"]
        if e["src"] in service_set and e["dst"] in service_set
    }
    cycles = _cycles(services, edges)

    info = {c["name"]: c for c in graph["classes"]}
    internal_access = sorted({
        f"{e['src']}→{e['dst']}"
        for e in graph["class_edges"]
        if e["src"] in info and e["dst"] in info
        and info[e["src"]]["namespace"] != info[e["dst"]]["namespace"]
        and info[e["src"]]["namespace"] in service_set
        and info[e["dst"]]["namespace"] in service_set
        and not info[e["dst"]]["abstract"]
        and set(e["kinds"]) & {"field", "inherit"}
    })
    global_classes = sorted(c["name"] for c in graph["classes"] if c["namespace"] == "<global>")
    degenerate = len(services) < min_services

    return {
        "style": "microservices",
        "conformant": not degenerate and not cycles and not internal_access,
        "services": services,
        "degenerate": degenerate,
        "cycles": cycles,
        "internal_access": internal_access,
        "global_classes": global_classes,
    }


def check(graph: dict, style: str, **options) -> dict:
    if style == "microservices":
        return check_microservices(graph)
    return check_prescribed(graph, style, **options)
