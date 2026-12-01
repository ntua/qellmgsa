# Analyzer versions on the development set

| Version | Precision | Recall | Exact edge match | Verdict agreement |
|---|---|---|---|---|
| v1 | 0.923 | 0.909 | 133/150 | 146/150 |
| v2 | 0.992 | 0.997 | 148/150 | 150/150 |

Runs fixed by v2 (v1 differs from the annotation, v2 matches): 15
Runs broken by v2 (v1 matches the annotation, v2 differs): 0

Per-run detail: `comparison.csv`.
