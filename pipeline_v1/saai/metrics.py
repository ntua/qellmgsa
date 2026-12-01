"""Structural metrics computed from the dependency graph of one header.

Undefined values are returned as None and must be excluded from averages.
"""

from __future__ import annotations

from collections import defaultdict


def namespace_metrics(graph: dict) -> dict[str, dict]:
    members: dict[str, list[str]] = defaultdict(list)
    abstract: dict[str, int] = defaultdict(int)
    for cls in graph["classes"]:
        members[cls["namespace"]].append(cls["name"])
        abstract[cls["namespace"]] += int(cls["abstract"])

    uses: dict[str, set[str]] = defaultdict(set)
    used_by: dict[str, set[str]] = defaultdict(set)
    for edge in graph["namespace_edges"]:
        uses[edge["src"]].add(edge["dst"])
        used_by[edge["dst"]].add(edge["src"])

    names = set(graph.get("namespaces", [])) | set(members) | set(uses) | set(used_by)
    result = {}
    for ns in sorted(names):
        ce, ca = len(uses[ns]), len(used_by[ns])
        n_classes = len(members[ns])
        instability = ce / (ca + ce) if ca + ce else None
        abstractness = abstract[ns] / n_classes if n_classes else None
        distance = (
            abs(abstractness + instability - 1)
            if abstractness is not None and instability is not None else None
        )
        result[ns] = {
            "classes": n_classes,
            "abstract_classes": abstract[ns],
            "Ca": ca,
            "Ce": ce,
            "uses": sorted(uses[ns]),
            "used_by": sorted(used_by[ns]),
            "I": instability,
            "A": abstractness,
            "D": distance,
            "H": cohesion(members[ns], graph["class_edges"]),
        }
    return result


def cohesion(class_names: list[str], class_edges: list[dict]) -> float | None:
    """Hyrynsalmi and Leppanen: connected unordered pairs over possible pairs."""
    n = len(class_names)
    if n < 2:
        return None
    inside = set(class_names)
    pairs = {
        frozenset((e["src"], e["dst"]))
        for e in class_edges
        if e["src"] in inside and e["dst"] in inside and e["src"] != e["dst"]
    }
    return len(pairs) / (n * (n - 1) / 2)
