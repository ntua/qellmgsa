# Validation of the analyzer

The namespace dependencies found by the analyzer are compared with a human
reading of the same C++ headers. Both sets are drawn from the dataset.

```
development/   150 annotated runs; the reading rules of the analyzer were derived here
  sample.csv   one row per run, with the annotated dependencies
  headers/     the C++ header of each run
  candidates/  per-run candidate lines (annotation aid, see below)
test/          250 further runs, used only to measure the finished analyzer
  sample.csv
  headers/
  candidates/
versions/      both analyzer versions on the development set (written by ../compare_versions.sh)
```

The test set takes six runs from 40 of the 42 combinations of project, style
and model and five from the other two (35 or 36 per model), and none of its runs is in the
development set. The analyzer in `../pipeline` was frozen before the test set
was scored, and the test set was scored once.

## How to annotate

Annotate without looking at the analyzer output. For each row of a `sample.csv`,
open the header at `header_path` and its page in `candidates/`, which lists the
lines a plain text search flags as possibly referring to another namespace. The
search is independent of the analyzer; it can miss references and can list lines
that are not dependencies, so read the file and decide.

- `annotated_namespace_edges`: every dependency between namespaces, as
  `Source→Target`, separated by `;` (for example `Controller→Model; View→Model`).
  Count a dependency the code clearly intends even if the code would not compile
  (for example a type used without its namespace prefix). An empty cell means
  the run has no dependency between namespaces.
  An empty cell means the run has no dependency between namespaces.

## Scoring

    PYTHONPATH=pipeline python -m saai.validation score validation/test/sample.csv work/results.jsonl

`../reproduce.sh` scores both sets and writes the
scores to `../results/`.
