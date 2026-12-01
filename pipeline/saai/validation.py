"""Validation of the dependency extractor against hand annotations.

`candidates`  writes, for each annotated header, the lines a plain text search
              flags as possibly referring to another namespace. The search is
              independent of the analyzer, so it does not reveal the
              analyzer's answer; annotators still read the file and decide.
`score`       compares annotated namespace edges with the analyzer's edges.
"""

from __future__ import annotations

import argparse
import csv
import json
import os
import re
from collections import defaultdict

from .conformance import check

SHEET_COLUMNS = [
    "id", "project", "architecture", "model", "prompt_type", "temperature", "header_path",
    "annotated_namespace_edges",
]


# Candidate lines (text search, independent of the analyzer)

NAMESPACE_OPEN = re.compile(r"\bnamespace\s+(\w+)\s*\{")
TYPE_DECL = re.compile(r"\b(?:class|struct|enum(?:\s+class)?)\s+(\w+)\b(?!\s*::)")
TYPE_ALIAS = re.compile(r"\busing\s+(\w+)\s*=")
USING_NAMESPACE = re.compile(r"\busing\s+namespace\s+((?:\w+::)*\w+)\s*;")
QUALIFIED = re.compile(r"(?<![\w:])(\w+)::")
IDENTIFIER = re.compile(r"(?<![\w:])([A-Za-z_]\w*)")


def _blank_non_code(code: str) -> str:
    """Replace comments and string or character literals with spaces, keeping line breaks."""
    out = list(code)
    i, n = 0, len(code)
    while i < n:
        ch, nxt = code[i], code[i + 1] if i + 1 < n else ""
        if ch == "/" and nxt == "/":
            end = code.find("\n", i)
            end = n if end == -1 else end
            out[i:end] = " " * (end - i)
            i = end
        elif ch == "/" and nxt == "*":
            end = code.find("*/", i + 2)
            end = n if end == -1 else end + 2
            for k in range(i, end):
                if code[k] != "\n":
                    out[k] = " "
            i = end
        elif ch in "\"'":
            j = i + 1
            while j < n and code[j] != ch and code[j] != "\n":
                j += 2 if code[j] == "\\" else 1
            for k in range(i + 1, min(j, n)):
                out[k] = " "
            i = j + 1
        else:
            i += 1
    return "".join(out)


def candidate_lines(code: str) -> dict:
    clean = _blank_non_code(code)
    raw_lines, clean_lines = code.split("\n"), clean.split("\n")

    spans = []
    for match in NAMESPACE_OPEN.finditer(clean):
        depth, i = 1, match.end()
        while i < len(clean) and depth:
            if clean[i] == "{":
                depth += 1
            elif clean[i] == "}":
                depth -= 1
            i += 1
        spans.append((clean.count("\n", 0, match.start()) + 1, clean.count("\n", 0, i) + 1, match.group(1)))

    owner = ["<global>"] * (len(raw_lines) + 2)
    for start, end, name in sorted(spans, key=lambda s: s[1] - s[0], reverse=True):
        for line in range(start, end + 1):
            owner[line] = name
    namespaces = {name for _, _, name in spans}

    declared: dict[str, set[str]] = defaultdict(set)
    for number, text in enumerate(clean_lines, start=1):
        for match in list(TYPE_DECL.finditer(text)) + list(TYPE_ALIAS.finditer(text)):
            declared[match.group(1)].add(owner[number])

    candidates = []
    for number, (raw, text) in enumerate(zip(raw_lines, clean_lines), start=1):
        if not text.strip() or text.lstrip().startswith("#"):
            continue
        block = owner[number]
        mentions, how = set(), set()
        for match in USING_NAMESPACE.finditer(text):
            target = match.group(1).split("::")[-1]
            if target in namespaces and target != block:
                mentions.add(target)
                how.add("using namespace")
        for match in QUALIFIED.finditer(text):
            name = match.group(1)
            if name in namespaces and name != block:
                mentions.add(name)
                how.add("qualified")
        for match in IDENTIFIER.finditer(text):
            homes = declared.get(match.group(1), set())
            if not homes or block in homes or text[match.end():match.end() + 2] == "::":
                continue
            others = {home for home in homes if home != "<global>"}
            if others:
                mentions |= others
                how.add("unqualified name")
        if mentions:
            candidates.append({
                "line": number, "block": block, "mentions": sorted(mentions),
                "how": sorted(how), "text": raw.strip(),
            })
    return {"namespaces": sorted(namespaces), "candidates": candidates}


def render_candidates(row: dict, code: str, found: dict) -> str:
    lines = [
        f"# Run {row['id']}",
        "",
        f"{row['project']} · {row['architecture']} · {row['model']} · {row['prompt_type']} · T={row['temperature']}",
        f"File: `{row['header_path']}` ({len(code.splitlines())} lines)",
        f"Namespaces declared in the file: {', '.join(found['namespaces']) or 'none'}",
        "",
        "Candidate lines from a plain text search. This is **not** the analyzer's result. "
        "The list can miss references (for example through aliases or macros) and can include "
        "lines that are not dependencies. Read the file and decide.",
        "",
    ]
    if not found["candidates"]:
        lines.append("_No candidate lines found. Check the file anyway._")
    by_block: dict[str, list[dict]] = defaultdict(list)
    for cand in found["candidates"]:
        by_block[cand["block"]].append(cand)
    for block in sorted(by_block, key=lambda b: (b == "<global>", b)):
        title = "outside any namespace" if block == "<global>" else f"block `{block}`"
        lines.append(f"## In {title}")
        lines.append("")
        for cand in by_block[block]:
            lines.append(f"- line {cand['line']} ({', '.join(cand['how'])}; mentions {', '.join(cand['mentions'])}): `{cand['text']}`")
        lines.append("")
    return "\n".join(lines)


# Scoring

def parse_edges(text: str) -> set[tuple[str, str]]:
    edges = set()
    for item in (text or "").replace(",", ";").split(";"):
        item = item.strip()
        if not item or item.lower() == "none":
            continue
        sep = "→" if "→" in item else "->"
        src, dst = (part.strip() for part in item.split(sep, 1))
        edges.add((src, dst))
    return edges


def score(sheet_rows: list[dict], analyzer_results: dict[str, dict]) -> dict:
    tp = fp = fn = exact = verdict_agree = scored = 0
    per_run = []
    for row in sheet_rows:
        if "annotator" in row and not row["annotator"] and not (row.get("annotated_namespace_edges") or "").strip():
            continue  # a sheet may mark rows still to annotate with an empty annotator; without that column every row counts
        result = analyzer_results.get(str(row["id"]))
        if result is None or "graph" not in result:
            continue
        truth = parse_edges(row["annotated_namespace_edges"])
        found = {(e["src"], e["dst"]) for e in result["graph"]["namespace_edges"]}
        tp += len(truth & found)
        fp += len(found - truth)
        fn += len(truth - found)
        exact += truth == found
        scored += 1

        style = row["architecture"]
        truth_graph = dict(result["graph"], namespace_edges=[{"src": s, "dst": d, "kinds": ["annotated"]} for s, d in sorted(truth)])
        agree = check(truth_graph, style)["conformant"] == check(result["graph"], style)["conformant"]
        verdict_agree += agree
        per_run.append({
            "id": row["id"], "missed": sorted(f"{s}→{d}" for s, d in truth - found),
            "extra": sorted(f"{s}→{d}" for s, d in found - truth), "verdict_agrees": agree,
        })

    precision = tp / (tp + fp) if tp + fp else None
    recall = tp / (tp + fn) if tp + fn else None
    f1 = 2 * precision * recall / (precision + recall) if precision and recall else None
    return {
        "runs_scored": scored,
        "edges": {"true_positive": tp, "false_positive": fp, "false_negative": fn},
        "precision": precision, "recall": recall, "f1": f1,
        "exact_match_rate": exact / scored if scored else None,
        "verdict_agreement_rate": verdict_agree / scored if scored else None,
        "per_run": per_run,
    }


# Command line

def _read_csv(path: str) -> list[dict]:
    with open(path, newline="", encoding="utf-8") as fh:
        return list(csv.DictReader(fh))


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest="command", required=True)

    p_cand = sub.add_parser("candidates")
    p_cand.add_argument("sheet")
    p_cand.add_argument("out_dir")

    p_score = sub.add_parser("score")
    p_score.add_argument("sheet")
    p_score.add_argument("results_jsonl")

    args = parser.parse_args()
    if args.command == "candidates":
        rows = _read_csv(args.sheet)
        base = os.path.dirname(os.path.abspath(args.sheet))
        os.makedirs(args.out_dir, exist_ok=True)
        index = ["# Candidate lines per run", "", "| run | style | model | lines in file | candidate lines |", "|---|---|---|---|---|"]
        for row in rows:
            with open(os.path.join(base, row["header_path"]), encoding="utf-8") as fh:
                code = fh.read()
            found = candidate_lines(code)
            with open(os.path.join(args.out_dir, f"{row['id']}.md"), "w", encoding="utf-8") as fh:
                fh.write(render_candidates(row, code, found))
            index.append(f"| [{row['id']}]({row['id']}.md) | {row['project']} {row['architecture']} | {row['model']} "
                         f"| {len(code.splitlines())} | {len(found['candidates'])} |")
        with open(os.path.join(args.out_dir, "index.md"), "w", encoding="utf-8") as fh:
            fh.write("\n".join(index) + "\n")
        print(f"wrote candidate lists for {len(rows)} runs to {args.out_dir}")

    else:
        results = {}
        with open(args.results_jsonl, encoding="utf-8") as fh:
            for line in fh:
                record = json.loads(line)
                results[str(record["row"]["id"])] = record
        print(json.dumps(score(_read_csv(args.sheet), results), indent=2, ensure_ascii=False))


if __name__ == "__main__":
    main()
