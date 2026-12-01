"""Analyse many headers and write one results table.

Input is a manifest (CSV) with one row per run and at least the columns
`id`, `architecture` and `header_path`. Any other columns (project, model,
prompt_type, temperature, run_index, ...) are copied to the output unchanged.

Outputs:
  <out>.jsonl  full graph, metrics and verdicts per run
  <out>.csv    one flat row per run, ready for aggregation
"""

from __future__ import annotations

import argparse
import csv
import json
from concurrent.futures import ProcessPoolExecutor
from statistics import mean

from .conformance import check, rule_for
from .extract import extract_file
from .metrics import namespace_metrics

PRESCRIBED_STYLES = ("3tier", "client-server", "mvc")


def _mean_defined(values):
    defined = [v for v in values if v is not None]
    return mean(defined) if defined else None


def analyse_run(row: dict) -> dict:
    style = row["architecture"]
    try:
        graph = extract_file(row["header_path"])
    except Exception as exc:  # a broken file must not stop the batch
        return {"row": row, "error": f"{type(exc).__name__}: {exc}"}

    metrics = namespace_metrics(graph)
    verdicts = {}
    if style in PRESCRIBED_STYLES:
        verdicts["primary"] = check(graph, style)
    elif style == "microservices":
        verdicts["primary"] = check(graph, "microservices")
    return {"row": row, "graph": graph, "metrics": metrics, "verdicts": verdicts}


def flatten(result: dict) -> dict:
    row = dict(result["row"])
    if "error" in result:
        row["analysis_error"] = result["error"]
        return row

    graph, metrics, verdicts = result["graph"], result["metrics"], result["verdicts"]
    primary = verdicts.get("primary", {})
    style = row["architecture"]

    row.update({
        "analysis_error": "",
        "parse_errors": graph["parse"]["errors"],
        "structural_parse_errors": graph["parse"]["structural_errors"],
        "cross_namespace_parse_errors": graph["parse"]["cross_namespace_errors"],
        "same_namespace_parse_errors": graph["parse"]["same_namespace_errors"],
        "missing_includes": ";".join(graph["parse"]["missing_includes"]),
        "recovered_cross_namespace_errors": graph["parse"].get("recovered_cross_namespace_errors", 0),
        "recovered_edges": ";".join(graph["parse"].get("recovered_edges", [])),
        "well_formed": graph["parse"].get("unrecovered_cross_namespace_errors",
                                          graph["parse"]["cross_namespace_errors"]) == 0,
        "strictly_well_formed": graph["parse"]["cross_namespace_errors"] == 0,
        "class_graph_complete": graph["parse"]["structural_errors"] == 0,
        "n_classes": len(graph["classes"]),
        "n_namespaces": len(metrics),
        "namespace_edges": ";".join(f"{e['src']}→{e['dst']}" for e in graph["namespace_edges"]),
        "namespace_aliases": ";".join(f"{k}={v}" for k, v in graph.get("namespace_aliases", {}).items()),
        "nested_namespaces": ";".join(graph.get("nested_namespaces", [])),
        "conformant": primary.get("conformant"),
        "n_violations": len(primary.get("violations", [])),
        "n_missing": len(primary.get("missing", [])),
        "violations": ";".join(primary.get("violations", [])),
        "missing": ";".join(primary.get("missing", [])),
        "extra_namespaces": ";".join(primary.get("extra_namespaces", [])),
        "absent_namespaces": ";".join(primary.get("absent_namespaces", [])),
        "mean_I": _mean_defined(m["I"] for m in metrics.values()),
        "mean_A": _mean_defined(m["A"] for m in metrics.values()),
        "mean_D": _mean_defined(m["D"] for m in metrics.values()),
        "mean_H": _mean_defined(m["H"] for m in metrics.values()),
    })


    if style == "microservices":
        row.update({
            "services": len(primary["services"]),
            "degenerate": primary["degenerate"],
            "cycles": ";".join("|".join(c) for c in primary["cycles"]),
            "internal_access": ";".join(primary["internal_access"]),
            "global_classes": ";".join(primary["global_classes"]),
        })

    if style in PRESCRIBED_STYLES:
        for ns in rule_for(style).prescribed:
            m = metrics.get(ns, {})
            for key in ("classes", "Ca", "Ce", "I", "A", "D", "H"):
                row[f"{ns}_{key}"] = m.get(key)
    return row


def run_batch(manifest: str, out: str, workers: int = 4) -> int:
    with open(manifest, newline="", encoding="utf-8") as fh:
        rows = list(csv.DictReader(fh))

    flat_rows = []
    with ProcessPoolExecutor(max_workers=workers) as pool, \
            open(f"{out}.jsonl", "w", encoding="utf-8") as jsonl:
        for result in pool.map(analyse_run, rows, chunksize=8):
            jsonl.write(json.dumps(result, ensure_ascii=False) + "\n")
            flat_rows.append(flatten(result))

    fieldnames: list[str] = []
    for r in flat_rows:
        for key in r:
            if key not in fieldnames:
                fieldnames.append(key)
    with open(f"{out}.csv", "w", newline="", encoding="utf-8") as fh:
        writer = csv.DictWriter(fh, fieldnames=fieldnames)
        writer.writeheader()
        writer.writerows(flat_rows)
    return len(flat_rows)


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("manifest")
    parser.add_argument("out", help="output path without extension")
    parser.add_argument("--workers", type=int, default=4)
    args = parser.parse_args()
    n = run_batch(args.manifest, args.out, args.workers)
    print(f"analysed {n} runs -> {args.out}.csv, {args.out}.jsonl")


if __name__ == "__main__":
    main()
