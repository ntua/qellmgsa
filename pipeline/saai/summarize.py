"""Aggregate batch results into the tables reported in the paper.

Primary scope: runs whose header is well formed. Every rate is given two
ways: pooled over runs, and with equal weight per model (the mean of
per-model rates).
"""

from __future__ import annotations

import argparse
from collections import Counter

import pandas as pd

BOOL_COLUMNS = ("well_formed", "strictly_well_formed", "class_graph_complete", "conformant", "degenerate")
STYLE_ORDER = ["3tier", "client-server", "mvc", "microservices"]


def load(results_csv: str) -> pd.DataFrame:
    df = pd.read_csv(results_csv, low_memory=False)
    for col in BOOL_COLUMNS:
        if col in df.columns:
            df[col] = df[col].map({True: True, False: False, "True": True, "False": False})
    return df


def select(df: pd.DataFrame, well_formed_only: bool = True, column: str = "well_formed") -> pd.DataFrame:
    out = df[df["analysis_error"].isna() | (df["analysis_error"] == "")] if "analysis_error" in df else df
    if well_formed_only:
        out = out[out[column]]
    return out


def rate(frame: pd.DataFrame, column: str) -> dict:
    values = frame[column].dropna().astype(bool)
    per_model = frame.dropna(subset=[column]).groupby("model")[column].apply(lambda s: s.astype(bool).mean())
    return {
        "runs": int(values.size),
        "pooled": float(values.mean()) if values.size else None,
        "equal_weight": float(per_model.mean()) if len(per_model) else None,
        "models": int(len(per_model)),
    }


def conformance_table(frame: pd.DataFrame) -> pd.DataFrame:
    rows = []
    for style in STYLE_ORDER:
        part = frame[frame["architecture"] == style]
        if part.empty:
            continue
        rows.append({"style": style, **rate(part, "conformant")})
    return pd.DataFrame(rows)


def failure_modes(frame: pd.DataFrame, top: int = 5) -> pd.DataFrame:
    rows = []
    for style in STYLE_ORDER[:3]:
        part = frame[frame["architecture"] == style]
        if part.empty:
            continue
        n = len(part)
        violations = Counter(e for text in part["violations"].fillna("") for e in text.split(";") if e)
        missing = Counter(e for text in part["missing"].fillna("") for e in text.split(";") if e)
        rows.append({
            "style": style, "runs": n,
            "any_violation": float((part["n_violations"] > 0).mean()),
            "any_missing": float((part["n_missing"] > 0).mean()),
            "extra_namespaces": float(part["extra_namespaces"].fillna("").ne("").mean()),
            "top_violations": "; ".join(f"{e} {c / n:.1%}" for e, c in violations.most_common(top)),
            "top_missing": "; ".join(f"{e} {c / n:.1%}" for e, c in missing.most_common(top)),
        })
    return pd.DataFrame(rows)


def microservices_table(frame: pd.DataFrame) -> pd.DataFrame:
    part = frame[frame["architecture"] == "microservices"]
    if part.empty:
        return pd.DataFrame()
    return pd.DataFrame([{
        "runs": len(part),
        "conformant": float(part["conformant"].mean()),
        "degenerate": float(part["degenerate"].mean()),
        "has_cycle": float(part["cycles"].fillna("").ne("").mean()),
        "internal_access": float(part["internal_access"].fillna("").ne("").mean()),
        "median_services": float(part["services"].median()),
    }])


def by_model(frame: pd.DataFrame) -> pd.DataFrame:
    table = frame.pivot_table(index="model", columns="architecture", values="conformant", aggfunc="mean")
    return table[[s for s in STYLE_ORDER if s in table.columns]]


def well_formed_table(df: pd.DataFrame) -> pd.DataFrame:
    table = df.pivot_table(index="model", columns="architecture", values="well_formed", aggfunc="mean")
    return table[[s for s in STYLE_ORDER if s in table.columns]]


EXPECTED_INSTABILITY = {
    "3tier": {"Presentation": "High", "Business": "Medium", "Data": "Low"},
    "client-server": {"Client": "High", "Server": "Low"},
    "mvc": {"Controller": "High", "View": "Medium", "Model": "Low"},
}
ROLE_METRICS = ("Ca", "Ce", "I", "A", "D")


def role_profiles(frame: pd.DataFrame) -> pd.DataFrame:
    """Metrics per prescribed namespace, equal weight per model.

    Averaging a metric over all namespaces of a run hides the style: in a
    three-tier chain the mean instability is 0.5 whatever the design. The
    profile is therefore reported per namespace role and compared with the
    instability level the style implies.
    """
    rows = []
    for style in ("3tier", "client-server", "mvc"):
        part = frame[frame["architecture"] == style]
        if part.empty:
            continue
        complete = part[part["class_graph_complete"]] if "class_graph_complete" in part else part
        for ns, level in EXPECTED_INSTABILITY[style].items():
            cols = [f"{ns}_{key}" for key in ROLE_METRICS]
            if not all(col in part for col in cols):
                continue
            per_model = part.groupby("model")[cols].mean()
            row = {"style": style, "namespace": ns}
            row["expected_I"] = level
            row.update({key: float(per_model[f"{ns}_{key}"].mean()) for key in ROLE_METRICS})
            cohesion = complete.groupby("model")[f"{ns}_H"].mean() if f"{ns}_H" in part else pd.Series(dtype=float)
            row["H"] = float(cohesion.mean()) if cohesion.notna().any() else None
            row["I_undefined"] = float(part[f"{ns}_I"].isna().mean())
            rows.append(row)
    return pd.DataFrame(rows)


def microservices_metrics(frame: pd.DataFrame) -> pd.DataFrame:
    """Run-level means over services (no prescribed roles), equal weight per model."""
    part = frame[frame["architecture"] == "microservices"]
    if part.empty:
        return pd.DataFrame()
    complete = part[part["class_graph_complete"]] if "class_graph_complete" in part else part
    per_model = part.groupby("model")[["mean_I", "mean_A", "mean_D"]].mean()
    cohesion = complete.groupby("model")["mean_H"].mean()
    return pd.DataFrame([{
        **per_model.mean().to_dict(),
        "mean_H": float(cohesion.mean()) if cohesion.notna().any() else None,
    }])


def report(df: pd.DataFrame) -> str:
    primary = select(df, True)
    sensitivity = select(df, False)
    fmt = lambda t: t.to_markdown(index=False, floatfmt=".3f") if not t.empty else "(none)"
    sections = [
        f"# Results summary\n\nPrimary scope: well-formed runs (every cross-namespace parse error "
        f"recovered to a single namespace edge; cohesion additionally requires a complete class graph) "
        f"({len(primary)} of {len(df)} runs). "
        f"Sensitivity scope: all {len(sensitivity)} runs.",
        "## Well-formed share of runs (model x style)\n\n" + well_formed_table(df).to_markdown(floatfmt=".3f"),
        "## Conformance, primary scope\n\n" + fmt(conformance_table(primary)),
        "## Conformance, sensitivity scope (all runs, including malformed ones)\n\n" + fmt(conformance_table(sensitivity)),
    ]
    if "strictly_well_formed" in df:
        strict = select(df, True, column="strictly_well_formed")
        sections.append(
            f"## Conformance, sensitivity scope (runs with no cross-namespace parse error, "
            f"{len(strict)} runs)\n\n" + fmt(conformance_table(strict))
        )
    sections += [
        "## Failure modes, primary scope\n\n" + fmt(failure_modes(primary)),
        "## Microservices checks, primary scope\n\n" + fmt(microservices_table(primary)),
        "## Conformance by model, primary scope\n\n" + by_model(primary).to_markdown(floatfmt=".3f"),
        "## Namespace role profiles (equal weight per model), primary scope\n\n" + fmt(role_profiles(primary)),
        "## Microservices: run-level metric means over services (equal weight per model), primary scope\n\n"
        + fmt(microservices_metrics(primary)),
    ]
    return "\n\n".join(sections) + "\n"


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("results_csv")
    parser.add_argument("out_md")
    args = parser.parse_args()
    text = report(load(args.results_csv))
    with open(args.out_md, "w", encoding="utf-8") as fh:
        fh.write(text)
    print(text)


if __name__ == "__main__":
    main()
