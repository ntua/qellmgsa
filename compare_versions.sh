#!/usr/bin/env bash
# Run both analyzer versions on the development set and compare each with the
# annotation, run by run.
#
#   PYTHON=python3 WORKERS=8 ./compare_versions.sh
#
# pipeline_v1/  first version of the analyzer (reads each header as the compiler does, with the common standard headers added)
# pipeline/     current version (with the reading rules)
set -euo pipefail
cd "$(dirname "$0")"

PY="${PYTHON:-python3}"
WORKERS="${WORKERS:-4}"
SET=validation/development
OUT=validation/versions
mkdir -p work/versions "$OUT"

"$PY" - <<'PYEOF'
import csv, os
rows = list(csv.DictReader(open("validation/development/sample.csv", newline="", encoding="utf-8")))
with open("work/versions/manifest.csv", "w", newline="", encoding="utf-8") as fh:
    w = csv.DictWriter(fh, fieldnames=["id", "architecture", "header_path"])
    w.writeheader()
    for r in rows:
        w.writerow({"id": r["id"], "architecture": r["architecture"],
                    "header_path": os.path.abspath(os.path.join("validation/development", r["header_path"]))})
PYEOF

for version in v1 v2; do
  code=pipeline; [ "$version" = v1 ] && code=pipeline_v1
  echo "$version: analysing the development set"
  PYTHONPATH="$PWD/$code" "$PY" -m saai.batch work/versions/manifest.csv "work/versions/$version" --workers "$WORKERS" > /dev/null
  cp "work/versions/$version.csv" "$OUT/${version}_results.csv"
  PYTHONPATH="$PWD/pipeline" "$PY" -m saai.validation score "$SET/sample.csv" "work/versions/$version.jsonl" \
    > "$OUT/${version}_score.json"
done

"$PY" - <<'PYEOF'
import csv, json
out = "validation/versions"
def edges(text):
    return {e.strip() for e in (text or "").replace("->", "→").split(";") if e.strip() and e.strip().lower() != "none"}
sheet = {r["id"]: r for r in csv.DictReader(open("validation/development/sample.csv", newline="", encoding="utf-8"))}
res = {v: {r["id"]: r for r in csv.DictReader(open(f"{out}/{v}_results.csv", newline="", encoding="utf-8"))} for v in ("v1", "v2")}
rows = []
for run_id, s in sheet.items():
    truth = edges(s["annotated_namespace_edges"])
    row = {"id": run_id, "project": s["project"], "architecture": s["architecture"], "model": s["model"],
           "annotated": "; ".join(sorted(truth))}
    for v in ("v1", "v2"):
        found = edges(res[v][run_id]["namespace_edges"])
        row[f"{v}_edges"] = "; ".join(sorted(found))
        row[f"{v}_matches"] = found == truth
        row[f"{v}_missed"] = "; ".join(sorted(truth - found))
        row[f"{v}_extra"] = "; ".join(sorted(found - truth))
    v2 = res["v2"][run_id]
    rules = [name for name, col in (("forward-declaration alias", "namespace_aliases"), ("nested namespaces", "nested_namespaces"),
                                    ("recovered edges", "recovered_edges"), ("missing includes removed", "missing_includes")) if v2.get(col)]
    row["v2_rules_applied"] = "; ".join(rules)
    rows.append(row)
with open(f"{out}/comparison.csv", "w", newline="", encoding="utf-8") as fh:
    w = csv.DictWriter(fh, fieldnames=list(rows[0])); w.writeheader(); w.writerows(rows)

lines = ["# Analyzer versions on the development set", "",
         "| Version | Precision | Recall | Exact edge match | Verdict agreement |",
         "|---|---|---|---|---|"]
for v in ("v1", "v2"):
    c = json.load(open(f"{out}/{v}_score.json"))
    n = c["runs_scored"]
    lines.append(f"| {v} | {c['precision']:.3f} | {c['recall']:.3f} | {round(c['exact_match_rate'] * n)}/{n} | "
                 f"{round(c['verdict_agreement_rate'] * n)}/{n} |")
fixed = sum(1 for r in rows if not r["v1_matches"] and r["v2_matches"])
broken = sum(1 for r in rows if r["v1_matches"] and not r["v2_matches"])
lines += ["", f"Runs fixed by v2 (v1 differs from the annotation, v2 matches): {fixed}",
          f"Runs broken by v2 (v1 matches the annotation, v2 differs): {broken}",
          "", "Per-run detail: `comparison.csv`."]
open(f"{out}/summary.md", "w", encoding="utf-8").write("\n".join(lines) + "\n")
print("\n".join(lines))
PYEOF

{
  echo "development set sha1: $(cat "$SET"/sample.csv | shasum | cut -d' ' -f1)"
  echo "python: $("$PY" --version 2>&1)"
  echo "libclang: $("$PY" -m pip show libclang 2>/dev/null | grep '^Version' | cut -d' ' -f2)"
  echo "compiler for standard headers: $("${SAAI_CXX:-clang++}" --version | head -1)"
  echo "finished: $(date '+%Y-%m-%d %H:%M:%S')"
} > "$OUT"/RUN.txt
cat "$OUT"/RUN.txt
