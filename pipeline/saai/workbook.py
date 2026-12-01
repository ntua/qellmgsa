"""Write the results workbook: one sheet with every run, and one sheet
per research question whose tables are Excel formulas over that sheet, each
with a native Excel chart that can be restyled.

Scope: every run of the dataset (five per condition, 180 per model).
"Design" figures use well-formed runs; "strict" figures use
strictly well-formed runs.
"""

from __future__ import annotations

import argparse
import json

import pandas as pd
from openpyxl import Workbook
from openpyxl.chart import BarChart, Reference
from openpyxl.formatting.rule import ColorScaleRule
from openpyxl.styles import Alignment, Font, PatternFill
from openpyxl.utils import get_column_letter

STYLES = ["3tier", "client-server", "mvc", "microservices"]
MODELS = ["claude", "gemini", "gpt5.2", "grok", "mistral", "deepseek", "qwen"]
ROLES = {
    "3tier": [("Presentation", "High"), ("Business", "Medium"), ("Data", "Low")],
    "client-server": [("Client", "High"), ("Server", "Low")],
    "mvc": [("Controller", "High"), ("View", "Medium"), ("Model", "Low")],
}
EDGES = {
    "3tier": ["Presentation→Business", "Business→Data", "Presentation→Data", "Business→Presentation",
              "Data→Business", "Data→Presentation"],
    "client-server": ["Client→Server", "Server→Client"],
    "mvc": ["Controller→Model", "Controller→View", "View→Model", "View→Controller", "Model→Controller",
            "Model→View"],
}
RULES = {  # classical MVC; any edge not listed is forbidden
    "3tier": {"Presentation→Business": "required", "Business→Data": "required"},
    "client-server": {"Client→Server": "required"},
    "mvc": {"Controller→Model": "required", "Controller→View": "required", "View→Model": "permitted",
            "View→Controller": "permitted"},
}
METRICS = ["Ca", "Ce", "I", "A", "D", "H"]
FONT = "Arial"
HEADER_FILL = PatternFill("solid", fgColor="DDE3EA")


def _bool(series):
    return series.map({True: 1, False: 0, "True": 1, "False": 0})


def runs_table(results: pd.DataFrame) -> pd.DataFrame:
    d = results.copy()
    out = d[["id", "project", "architecture", "model", "model_class", "prompt_type", "temperature",
             "run_index"]].copy()
    out["main"] = 1  # every run in the sheet is analyzed
    for col in ("well_formed", "strictly_well_formed", "class_graph_complete"):
        out[col] = _bool(d[col])
    out["coding_defect"] = 1 - out["strictly_well_formed"]
    out["conformant"] = _bool(d["conformant"])
    rigid = d["architecture"].isin(ROLES)
    out["any_violation"] = (d["n_violations"] > 0).astype(int).where(rigid)
    out["any_missing"] = (d["n_missing"] > 0).astype(int).where(rigid)
    out["extra_namespaces"] = d["extra_namespaces"].fillna("").ne("").astype(int).where(rigid)
    out["problems"] = (d["n_violations"] + d["n_missing"]).where(rigid)
    edges = d["namespace_edges"].fillna("").str.split(";").map(set)
    for style, names in EDGES.items():
        for edge in names:
            out[edge] = [int(edge in e) if a == style else None for e, a in zip(edges, d["architecture"])]
    ms = d["architecture"] == "microservices"
    out["ms_degenerate"] = _bool(d["degenerate"]).where(ms)
    out["ms_cycle"] = d["cycles"].fillna("").ne("").astype(int).where(ms)
    out["ms_internal_access"] = d["internal_access"].fillna("").ne("").astype(int).where(ms)
    out["ms_services"] = d["services"].where(ms)
    for roles in ROLES.values():
        for ns, _ in roles:
            for m in METRICS:
                out[f"{ns}_{m}"] = d[f"{ns}_{m}"]
    for m in ("I", "A", "D", "H"):
        out[f"ms_mean_{m}"] = d[f"mean_{m}"].where(ms)
    return out.sort_values("id").reset_index(drop=True)



class Sheet:
    def __init__(self, wb, title, note):
        self.ws = wb.create_sheet(title)
        self.ws["A1"] = title
        self.ws["A1"].font = Font(name=FONT, bold=True, size=13)
        self.ws["A2"] = note
        self.ws["A2"].font = Font(name=FONT, italic=True)
        self.row = 4

    def table(self, title, header, rows, chart=None, pct_from=1):
        ws, top = self.ws, self.row
        ws.cell(top, 1, title).font = Font(name=FONT, bold=True)
        for j, h in enumerate(header, 1):
            c = ws.cell(top + 1, j, h)
            c.font, c.fill = Font(name=FONT, bold=True), HEADER_FILL
            c.alignment = Alignment(wrap_text=True)
        for i, r in enumerate(rows):
            for j, v in enumerate(r, 1):
                c = ws.cell(top + 2 + i, j, v)
                c.font = Font(name=FONT)
                if j > pct_from and chart != "count":
                    c.number_format = "0.0%"
        last = top + 1 + len(rows)
        if chart and chart != "count":
            bar = BarChart()
            bar.type, bar.grouping, bar.title = "col", "clustered", title
            bar.y_axis.number_format = "0%"
            bar.y_axis.scaling.min, bar.y_axis.scaling.max = 0, 1
            cols = chart if isinstance(chart, list) else list(range(2, len(header) + 1))
            for col in cols:
                bar.add_data(Reference(ws, min_col=col, min_row=top + 1, max_row=last), titles_from_data=True)
            bar.set_categories(Reference(ws, min_col=1, min_row=top + 2, max_row=last))
            bar.width, bar.height = 18, 8
            ws.add_chart(bar, f"{get_column_letter(len(header) + 2)}{top}")
            self.row = max(last, top + 16) + 3
        else:
            self.row = last + 3
        return top + 2


def build(results_csv: str, out: str, validation: list[tuple[str, str, str]] = ()) -> None:
    results = pd.read_csv(results_csv, low_memory=False)
    runs = runs_table(results)
    n = len(runs) + 1
    col = {name: get_column_letter(i + 1) for i, name in enumerate(runs.columns)}

    def rng(name):
        return f"Runs!${col[name]}$2:${col[name]}${n}"

    def cond(**kw):
        parts = []
        for k, v in kw.items():
            parts += [rng(k), f'"{v}"' if isinstance(v, str) else str(v)]
        return ",".join(parts)

    def avg(value, **kw):
        return f"=IFERROR(AVERAGEIFS({rng(value)},{cond(**kw)}),\"\")"

    def avg_per_model(value, **kw):
        """Mean of the per-model means, so that each model counts equally."""
        total = "+".join(f"IFERROR(AVERAGEIFS({rng(value)},{cond(model=m, **kw)}),0)" for m in MODELS)
        models = "+".join(f'--(COUNTIFS({cond(model=m, **kw)},{rng(value)},"<>")>0)' for m in MODELS)
        return f'=IFERROR(({total})/({models}),"")'

    def count(**kw):
        return f"=COUNTIFS({cond(**kw)})"

    def sd(value, **kw):
        match = "*".join(f'({rng(k)}={chr(34) + v + chr(34) if isinstance(v, str) else v})' for k, v in kw.items())
        n = f"COUNTIFS({cond(**kw)})"
        mean = f"AVERAGEIFS({rng(value)},{cond(**kw)})"
        return f"=IFERROR(SQRT((SUMPRODUCT({match}*{rng(value)}^2)-{n}*{mean}^2)/({n}-1)),\"\")"

    def wilson(value, **kw):
        """95% Wilson interval of a share: lower, upper, and the distances below and above the share."""
        p = f"AVERAGEIFS({rng(value)},{cond(**kw)})"
        k = f'COUNTIFS({cond(**kw)},{rng(value)},"<>")'
        center = f"({p}+3.8416/(2*{k}))/(1+3.8416/{k})"
        half = f"1.96*SQRT({p}*(1-{p})/{k}+3.8416/(4*{k}^2))/(1+3.8416/{k})"
        lo, hi = f"MAX(0,{center}-{half})", f"MIN(1,{center}+{half})"
        return [f'=IFERROR({lo},"")', f'=IFERROR({hi},"")', f'=IFERROR({p}-{lo},"")', f'=IFERROR({hi}-{p},"")']

    def rate_table(sheet, title, header, labels, specs, chart):
        """A table of shares (formulas) followed by the 95% Wilson interval of every cell."""
        rows = [[lab] + [avg(v, **kw) for v, kw in row] for lab, row in zip(labels, specs)]
        sheet.table(title, header, rows, chart=chart)
        ci_header = [header[0]] + [f"{h} {part}" for h in header[1:] for part in ("lower", "upper", "minus", "plus")]
        ci_rows = [[lab] + [f for v, kw in row for f in wilson(v, **kw)] for lab, row in zip(labels, specs)]
        sheet.table(f"{title}: 95% Wilson interval", ci_header, ci_rows)

    def heat(ws, top, n_rows, n_cols, high_is_good):
        low, mid, high = ("F8696B", "FFEB84", "63BE7B") if high_is_good else ("63BE7B", "FFEB84", "F8696B")
        area = f"B{top}:{get_column_letter(n_cols + 1)}{top + n_rows - 1}"
        ws.conditional_formatting.add(area, ColorScaleRule(start_type="min", start_color=low, mid_type="percentile",
                                                           mid_value=50, mid_color=mid, end_type="max", end_color=high))

    wb = Workbook()
    readme = wb.active
    readme.title = "Readme"
    lines = [
        "Results workbook",
        "",
        "Source: analyzer results, 180 runs per model (" + results_csv.split("/")[-1] + ").",
        "Sheet 'Runs' has one row per run; every table on the other sheets is an Excel formula over it.",
        "Sheet names follow the paper's research questions: RQ1 (agreement of the analyzer with the annotation),",
        "RQ2 (architectural styles, models and metrics), RQ3 (prompt formulation, temperature and project size).",
        "Sheet 'Design vs strict reading' repeats conformance on strictly well-formed runs as a robustness check.",
        "Design figures: well-formed runs (dependencies resolved directly or through recovery).",
        "Strict figures: strictly well-formed runs (no recovery needed).",
        "Coding defects: share of runs with a cross-namespace reference the compiler cannot resolve.",
        "Metric means ignore undefined values (empty cells); the undefined share is given next to them.",
        "Tables marked '95% Wilson interval' give, for every share above them, the lower and upper bound and the",
        "distances below (minus) and above (plus) the share; use minus and plus as custom error bars in Excel charts.",
        "Validation table: scores of the analyzer against the annotated sets (values, not formulas).",
        "Charts are native Excel charts: restyle them freely; they update when the tables change.",
    ]
    for i, line in enumerate(lines, 1):
        readme.cell(i, 1, line).font = Font(name=FONT, bold=(i == 1), size=13 if i == 1 else 11)
    readme.column_dimensions["A"].width = 120

    ws = wb.create_sheet("Runs")
    for j, name in enumerate(runs.columns, 1):
        c = ws.cell(1, j, name)
        c.font, c.fill = Font(name=FONT, bold=True), HEADER_FILL
    for i, row in enumerate(runs.itertuples(index=False), 2):
        for j, v in enumerate(row, 1):
            if not (isinstance(v, float) and pd.isna(v)):
                ws.cell(i, j, v)
    ws.freeze_panes = "A2"

    label = {"3tier": "Three-tier", "client-server": "Client-server", "mvc": "MVC", "microservices": "Microservices"}

    s = Sheet(wb, "RQ2 Styles", "Conformance share of runs per style; design vs strict reading.")
    rows = []
    for st in STYLES:
        rows.append([label[st], avg("conformant", main=1, architecture=st, well_formed=1),
                     avg("conformant", main=1, architecture=st, strictly_well_formed=1)])
    s.table("Conformance by style", ["Style", "Design", "Strict"], rows, chart=[2, 3])
    labels, specs = [], []
    for st in STYLES:
        labels.append(label[st])
        specs.append([("conformant", dict(main=1, architecture=st, well_formed=1))])
    rate_table(s, "Conformance by style (design)", ["Style", "Design"], labels, specs, chart=None)
    rows = [[label[st], count(main=1, architecture=st, well_formed=1),
             count(main=1, architecture=st, strictly_well_formed=1), count(main=1, architecture=st)] for st in STYLES]
    s.table("Runs per style", ["Style", "Design (well formed)", "Strict", "All main-scope runs"], rows, chart="count")
    rows = [[label[st], avg("any_violation", main=1, architecture=st, well_formed=1),
             avg("any_missing", main=1, architecture=st, well_formed=1),
             avg("extra_namespaces", main=1, architecture=st, well_formed=1)] for st in ROLES]
    s.table("Failure modes (share of runs)", ["Style", "Any forbidden edge", "Any missing required edge",
                                              "Extra namespaces"], rows, chart=[2, 3, 4])
    for st, names in EDGES.items():
        rows = [[e, avg(e, main=1, architecture=st, well_formed=1), RULES[st].get(e, "forbidden")] for e in names]
        s.table(f"{label[st]}: share of runs containing each edge", ["Edge", "Share of runs", "Rule"], rows,
                chart=[2])
    rows = [["Share of runs conformant", avg("conformant", main=1, architecture="microservices", well_formed=1)],
            ["Fewer than two services", avg("ms_degenerate", main=1, architecture="microservices", well_formed=1)],
            ["Service dependency cycle", avg("ms_cycle", main=1, architecture="microservices", well_formed=1)],
            ["Holds a concrete class of another service",
             avg("ms_internal_access", main=1, architecture="microservices", well_formed=1)]]
    s.table("Microservices checks", ["Check", "Share of runs"], rows, chart=[2])

    s = Sheet(wb, "RQ2 Models", "Conformance per model and style; coding defects per model.")
    for title, wf in (("Conformance by model (design)", "well_formed"),
                      ("Conformance by model (strict)", "strictly_well_formed")):
        rows = [[m] + [avg("conformant", main=1, model=m, architecture=st, **{wf: 1}) for st in STYLES]
                for m in MODELS]
        s.table(title, ["Model"] + [label[st] for st in STYLES], rows, chart=[2, 3, 4, 5])
    specs = [[("conformant", dict(main=1, model=m, architecture=st, well_formed=1)) for st in STYLES]
             + [("conformant", dict(main=1, model=m, well_formed=1))] for m in MODELS]
    rate_table(s, "Conformance by model with intervals (design)", ["Model"] + [label[st] for st in STYLES]
               + ["All styles"], MODELS, specs, chart=None)
    rate_table(s, "Conformance by model class (design, all styles)", ["Model class", "All styles"],
               ["proprietary", "open-weight"],
               [[("conformant", dict(main=1, model_class=c, well_formed=1))] for c in ("proprietary", "open-weight")],
               chart=[2])
    rate_table(s, "Coding defects with intervals (all styles)", ["Model", "All styles"], MODELS,
               [[("coding_defect", dict(main=1, model=m))] for m in MODELS], chart=None)
    rows = [[m] + [avg("coding_defect", main=1, model=m, architecture=st) for st in STYLES]
            + [avg("coding_defect", main=1, model=m)] for m in MODELS]
    s.table("Coding defects: share of runs with an unresolved cross-namespace reference",
            ["Model"] + [label[st] for st in STYLES] + ["All styles"], rows, chart=[6])

    s = Sheet(wb, "RQ2 Metrics", "Main scope, well-formed runs (H: complete class graph). Means ignore undefined values.")
    rows = []
    for st, roles in ROLES.items():
        for ns, expected in roles:
            r = [f"{label[st]}: {ns}", expected]
            for m in METRICS:
                extra = {"class_graph_complete": 1} if m == "H" else {"well_formed": 1}
                r.append(avg_per_model(f"{ns}_{m}", main=1, architecture=st, **extra))
            base = cond(main=1, architecture=st, well_formed=1)
            r.append(f'=IFERROR(1-COUNTIFS({base},{rng(ns + "_I")},"<>")/COUNTIFS({base}),"")')
            rows.append(r)
    top = s.table("Namespace role profiles (each model counts equally)", ["Namespace", "Expected I", "Ca", "Ce", "I", "A", "D", "H",
                                              "I undefined"], rows, chart=[5], pct_from=99)
    for i in range(len(rows)):
        for j in range(3, 10):
            s.ws.cell(top + i, j).number_format = "0.00"
        s.ws.cell(top + i, 9).number_format = "0.0%"
    rows = [[m] + [avg(f"ms_mean_{x}", main=1, model=m, architecture="microservices",
                       **({"class_graph_complete": 1} if x == "H" else {"well_formed": 1})) for x in "IADH"]
            for m in MODELS]
    top = s.table("Microservices: run-level metric means over services", ["Model", "I", "A", "D", "H"], rows,
                  chart=[2, 3, 4, 5], pct_from=99)
    for i in range(len(rows)):
        for j in range(2, 6):
            s.ws.cell(top + i, j).number_format = "0.00"

    s = Sheet(wb, "RQ3 Prompt", "Conformance per style and prompt formulation.")
    for title, wf in (("Conformance by prompt (design)", "well_formed"),
                      ("Conformance by prompt (strict)", "strictly_well_formed")):
        rows = [[label[st], avg("conformant", main=1, architecture=st, prompt_type="frnfr", **{wf: 1}),
                 avg("conformant", main=1, architecture=st, prompt_type="srs", **{wf: 1})] for st in STYLES]
        s.table(title, ["Style", "FR-NFR", "SRS"], rows, chart=[2, 3])
    rate_table(s, "Conformance by prompt with intervals (design)", ["Style", "FR-NFR", "SRS"],
               [label[st] for st in STYLES],
               [[("conformant", dict(main=1, architecture=st, prompt_type=q, well_formed=1)) for q in ("frnfr", "srs")]
                for st in STYLES], chart=None)
    rows = [[m] + [avg("conformant", main=1, model=m, prompt_type=p, well_formed=1) for p in ("frnfr", "srs")]
            for m in MODELS]
    s.table("Conformance by model and prompt (design, all styles)", ["Model", "FR-NFR", "SRS"], rows, chart=[2, 3])

    s = Sheet(wb, "RQ3 Temperature", "Conformance and spread of problems per temperature.")
    temps = [0.0, 0.2, 0.5]
    for title, wf in (("Conformance by temperature (design)", "well_formed"),
                      ("Conformance by temperature (strict)", "strictly_well_formed")):
        rows = [[label[st]] + [avg("conformant", main=1, architecture=st, temperature=t, **{wf: 1}) for t in temps]
                for st in STYLES]
        s.table(title, ["Style", "T=0.0", "T=0.2", "T=0.5"], rows, chart=[2, 3, 4])
    rate_table(s, "Conformance by temperature with intervals (design)", ["Style", "T=0.0", "T=0.2", "T=0.5"],
               [label[st] for st in STYLES],
               [[("conformant", dict(main=1, architecture=st, temperature=t, well_formed=1)) for t in temps]
                for st in STYLES], chart=None)
    rigid = ["3tier", "client-server", "mvc"]
    header = ["Model"] + [f"{label[st]}, T={t}" for st in rigid for t in temps]
    rows = [[m] + [sd("problems", main=1, model=m, architecture=st, temperature=t, well_formed=1)
                   for st in rigid for t in temps] for m in MODELS]
    top = s.table("Heatmap: standard deviation of problems (forbidden + missing edges) per run", header, rows,
                  chart="count")
    for i in range(len(rows)):
        for j in range(2, len(header) + 1):
            s.ws.cell(top + i, j).number_format = "0.00"
    heat(s.ws, top, len(rows), len(header) - 1, high_is_good=False)
    header = ["Model"] + [f"{label[st]}, T={t}" for st in STYLES for t in temps]
    rows = [[m] + [avg("conformant", main=1, model=m, architecture=st, temperature=t, well_formed=1)
                   for st in STYLES for t in temps] for m in MODELS]
    top = s.table("Heatmap: conformance per model, style and temperature (design)", header, rows)
    heat(s.ws, top, len(rows), len(header) - 1, high_is_good=True)
    s = Sheet(wb, "RQ3 Project size", "Three-tier and microservices, the two styles run on both projects.")
    rate_table(s, "Conformance by project (design, all models)", ["Style", "DCC", "MyCharts"],
               [label[st] for st in ("3tier", "microservices")],
               [[("conformant", dict(main=1, architecture=st, project=p, well_formed=1)) for p in ("DCC", "MYCHARTS")]
                for st in ("3tier", "microservices")], chart=[2, 3])
    for st in ("3tier", "microservices"):
        rate_table(s, f"{label[st]}: conformance by model and project (design)", ["Model", "DCC", "MyCharts"], MODELS,
                   [[("conformant", dict(main=1, model=m, architecture=st, project=p, well_formed=1))
                     for p in ("DCC", "MYCHARTS")] for m in MODELS], chart=[2, 3])
    rate_table(s, "Prompt effect by project (design)", ["Style and project", "FR-NFR", "SRS"],
               [f"{label[st]} {p}" for st in ("3tier", "microservices") for p in ("DCC", "MYCHARTS")],
               [[("conformant", dict(main=1, architecture=st, project=p, prompt_type=q, well_formed=1))
                 for q in ("frnfr", "srs")] for st in ("3tier", "microservices") for p in ("DCC", "MYCHARTS")],
               chart=[2, 3])

    s = Sheet(wb, "Design vs strict reading", "Conformance per style under the design and the strict reading.")
    rows = []
    for st in STYLES:
        rows.append([label[st], avg("conformant", main=1, architecture=st, well_formed=1),
                     avg("conformant", main=1, architecture=st, strictly_well_formed=1)])
    s.table("Conformance by style and reading", ["Style", "Design", "Strict"], rows, chart=[2, 3])

    if validation:
        s = Sheet(wb, "RQ1 Validation", "Analyzer against the hand-annotated runs (values from the validation scores).")
        rows = []
        for label, score_json in validation:
            c = json.load(open(score_json))
            rows.append([label, c["precision"], c["recall"], c["exact_match_rate"], c["verdict_agreement_rate"]])
        s.table("Agreement with the annotation", ["Analyzer and set", "Precision", "Recall", "Exact dependency set",
                                                  "Same verdict"],
                rows, chart=[2, 3, 4, 5])

    if "RQ1 Validation" in wb.sheetnames:  # RQ1 first, after the Readme and Runs sheets
        wb.move_sheet("RQ1 Validation", offset=2 - wb.sheetnames.index("RQ1 Validation"))
    for sheet in wb.worksheets[2:]:
        sheet.column_dimensions["A"].width = 34
        for letter in "BCDEFGHI":
            sheet.column_dimensions[letter].width = 14
    wb.save(out)


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("results_csv")
    parser.add_argument("out_xlsx")
    parser.add_argument("--validation", action="append", default=[], metavar="LABEL:SCORE_JSON",
                        help="validation scores to tabulate (repeatable)")
    args = parser.parse_args()
    build(args.results_csv, args.out_xlsx, [tuple(v.split(":", 1)) for v in args.validation])
    print(f"wrote {args.out_xlsx}")


if __name__ == "__main__":
    main()
