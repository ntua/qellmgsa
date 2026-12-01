#!/usr/bin/env bash
# Rebuild every result in results/ from dataset/runs.csv.gz.
#
#   PYTHON=python3 WORKERS=8 ./reproduce.sh
#
# Needs Python with pipeline/requirements.txt installed and a clang++ on PATH
# (or SAAI_CXX pointing to one), used only to locate the C++ standard headers.
set -euo pipefail
cd "$(dirname "$0")"

PY="${PYTHON:-python3}"
WORKERS="${WORKERS:-4}"
export PYTHONPATH="$PWD/pipeline"
mkdir -p work results
started="$(date '+%Y-%m-%d %H:%M:%S')"

echo "1/6 tests"
"$PY" -m pytest pipeline/tests -q

echo "2/6 header files and manifest"
"$PY" -m saai.manifest dataset/runs.csv.gz work

echo "3/6 analysis of every run"
"$PY" -m saai.batch work/manifest.csv work/results --workers "$WORKERS"
cp work/results.csv results/results.csv
gzip -n -c work/results.jsonl > results/results.jsonl.gz

echo "4/6 validation against the annotated sets"
for set in development test; do
  "$PY" -m saai.validation score "validation/$set/sample.csv" work/results.jsonl > "results/validation_${set}.json"
done

echo "5/6 first analyzer version on the development set"
PYTHON="$PY" WORKERS="$WORKERS" ./compare_versions.sh > /dev/null

echo "6/6 summary and workbook"
"$PY" -m saai.summarize results/results.csv results/summary.md > /dev/null
"$PY" -m saai.workbook results/results.csv results/results.xlsx \
  --validation "Version 1, development set:validation/versions/v1_score.json" \
  --validation "Version 2, development set:validation/versions/v2_score.json" \
  --validation "Version 2, test set:results/validation_test.json" \
  > /dev/null

{
  echo "dataset sha1: $(shasum dataset/runs.csv.gz | cut -d' ' -f1)"
  echo "python: $("$PY" --version 2>&1)"
  echo "libclang: $("$PY" -m pip show libclang 2>/dev/null | grep '^Version' | cut -d' ' -f2)"
  echo "compiler for standard headers: $("${SAAI_CXX:-clang++}" --version | head -1)"
  echo "workers: $WORKERS"
  echo "started: $started"
  echo "finished: $(date '+%Y-%m-%d %H:%M:%S')"
  echo "runs analysed: $(($(wc -l < results/results.csv) - 1))"
} > results/RUN.txt
cat results/RUN.txt
