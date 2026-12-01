# Replication package: Quantitative Evaluation of LLM-Generated Software Architectures

This package contains the dataset, the analysis tool (two versions), the
annotated validation sets, and every result reported in the paper. Every
result can be rebuilt from the dataset with one script; no language model is
queried.

It accompanies the paper

> Christos Hadjichristofi, Fragkiska G. Kiminou, and Vassilios Vescoukis.
> *Quantitative Evaluation of LLM-Generated Software Architectures.*
> Manuscript under review, 2026.

<!-- TODO before publishing: add the venue and DOI once known -->

## Contents

```
dataset/
  runs.csv.gz        the 1,260 runs: conditions, prompt id, raw response, extracted C++ header
  prompts.csv        the prompt texts, with the number of runs using each
pipeline/            the analyzer used for all results (see pipeline/METHOD.md)
pipeline_v1/         the first version of the analyzer, kept for the comparison of versions
validation/          the annotated development and test sets (see validation/README.md)
results/             every result, rebuilt by reproduce.sh
reproduce.sh         rebuilds results/ from dataset/
compare_versions.sh  runs both analyzer versions on the development set
```

## Dataset

Each run is one prompt sent to one model and the C++ header it returned. The
design is full factorial:

| Factor | Levels |
|---|---|
| Model | seven LLMs, see the table below |
| Project | DCC (small desktop application), MyCharts (larger web system) |
| Architectural style | DCC: three-tier, client-server, MVC, microservices; MyCharts: three-tier, microservices |
| Prompt form | FR-NFR (`frnfr`), SRS (`srs`) |
| Temperature | 0.0, 0.2, 0.5 |

| Model in the data | Identifier | Access |
|---|---|---|
| `gpt5.2` | `gpt-5_2-2025-12-11` | API |
| `claude` | `claude-opus-4-6` | API |
| `gemini` | `gemini-2.5-flash` | API |
| `grok` | `grok-4-0709` | API |
| `mistral` | `mistral-large-2512` | API |
| `qwen` | `qwen/qwen3-coder-next` | local, LM Studio, 4-bit, context 8,192 |
| `deepseek` | `deepseek-coder-v2-lite-instruct` | local, LM Studio, 6-bit (`Q6_K`), context 8,192 |

Every condition has five runs (`run_index` 1 to 5): 36 conditions per model,
180 runs per model, 1,260 runs in total. Run ids go from 1 to 1,260 in the
order model, project, style, prompt form, temperature, run.

Columns of `runs.csv.gz`: `id`, `project`, `architecture`, `model`,
`model_class` (proprietary or open-weight), `prompt_type`, `temperature`,
`run_index`, `prompt_id` (key into `prompts.csv`), `response` (the raw model
response), `cpp_code` (the C++ header extracted from it).

## Reproducing the results

Requirements: Python 3.10 or later, the packages in
`pipeline/requirements.txt`, and a `clang++` on the PATH (only used to locate
the C++ standard headers; set `SAAI_CXX` to use another compiler).

```bash
python3 -m pip install -r pipeline/requirements.txt
PYTHON=python3 WORKERS=8 ./reproduce.sh
```

The script runs the unit tests, writes one header per run, analyzes every run,
scores the analyzer against both annotated sets, compares the two analyzer
versions, and writes:

```
results/results.csv                     one row per run: well-formedness, conformance, violations, metrics
results/results.jsonl.gz                full dependency graph and metrics per run
results/summary.md                      the main tables
results/results.xlsx                    workbook, sheets named after the paper's research questions (formulas over the runs)
results/validation_*.json               analyzer against the development and test sets
results/RUN.txt                         dataset checksum and tool versions of the run
validation/versions/                    both analyzer versions on the development set
```

Because the analysis never calls a model, re-running the script reproduces the
reported values exactly.

## The analyzer

`pipeline/METHOD.md` describes how a header is parsed, how dependencies are
extracted, how conformance is judged for each style, and how the metrics are
defined. A single header can be analyzed with:

```bash
PYTHONPATH=pipeline python3 -m saai.cli path/to/header.hpp --style mvc
```

`pipeline_v1/` is the first version, which reads each header exactly as the
compiler does. `compare_versions.sh` runs both versions on the development set
and writes a run-by-run comparison to `validation/versions/`.

## How to cite

```bibtex
@misc{hadjichristofi2026quantitative,
  author = {Hadjichristofi, Christos and Kiminou, Fragkiska G. and Vescoukis, Vassilios},
  title  = {Quantitative Evaluation of {LLM}-Generated Software Architectures},
  year   = {2026},
  note   = {Manuscript under review. Replication package: https://github.com/ntua/qellmgsa}
}
```

## License

The code (`pipeline/`, `pipeline_v1/`, and the shell scripts) is licensed under the
[MIT License](LICENSE). The data (`dataset/`, `validation/`, and `results/`) is
licensed under [CC BY 4.0](LICENSE-DATA).
