import pandas as pd

from saai.summarize import conformance_table, rate, select


def frame(rows):
    base = {"analysis_error": "", "well_formed": True}
    return pd.DataFrame([{**base, **r} for r in rows])


def test_equal_weight_differs_from_pooled_when_replication_is_unequal():
    # one open-weight model with 4 conformant runs, one proprietary model with 1 non-conformant run
    df = frame(
        [{"model": "qwen", "architecture": "3tier", "conformant": True}] * 4
        + [{"model": "gpt5.2", "architecture": "3tier", "conformant": False}]
    )
    r = rate(df, "conformant")
    assert r["runs"] == 5
    assert r["pooled"] == 0.8
    assert r["equal_weight"] == 0.5


def test_primary_scope_drops_malformed_runs():
    df = frame([
        {"model": "qwen", "architecture": "mvc", "conformant": True},
        {"model": "qwen", "architecture": "mvc", "conformant": False, "well_formed": False},
    ])
    assert len(select(df, True)) == 1
    assert len(select(df, False)) == 2


def test_strict_sensitivity_scope_also_drops_runs_with_recovered_errors():
    df = frame([
        {"model": "qwen", "architecture": "mvc", "conformant": True, "strictly_well_formed": True},
        {"model": "qwen", "architecture": "mvc", "conformant": True, "strictly_well_formed": False},
    ])
    assert len(select(df, True)) == 2
    assert len(select(df, True, column="strictly_well_formed")) == 1


def test_mvc_reports_one_conformance_row():
    df = frame([
        {"model": "gpt5.2", "architecture": "mvc", "conformant": True},
        {"model": "gpt5.2", "architecture": "mvc", "conformant": False},
    ])
    table = conformance_table(df)
    assert list(table["style"]) == ["mvc"]
    assert "variant" not in table
    assert list(table["pooled"]) == [0.5]


def test_role_profiles_are_per_namespace_and_equal_weight_per_model():
    from saai.summarize import role_profiles

    def run(model, p_i, b_i, d_i):
        return {"model": model, "architecture": "3tier", "conformant": True, "class_graph_complete": True,
                "Presentation_Ca": 0, "Presentation_Ce": 1, "Presentation_I": p_i, "Presentation_A": 0.0, "Presentation_D": 0.0, "Presentation_H": None,
                "Business_Ca": 1, "Business_Ce": 1, "Business_I": b_i, "Business_A": 0.0, "Business_D": 0.5, "Business_H": 0.5,
                "Data_Ca": 1, "Data_Ce": 0, "Data_I": d_i, "Data_A": 0.0, "Data_D": 1.0, "Data_H": 1.0}

    df = frame([run("qwen", 1.0, 0.5, 0.0)] * 9 + [run("gpt5.2", 1.0, 1.0, 0.0)])
    table = role_profiles(df).set_index("namespace")
    assert table.loc["Presentation", "I"] == 1.0 and table.loc["Data", "I"] == 0.0
    assert table.loc["Business", "I"] == 0.75   # (0.5 for qwen + 1.0 for gpt5.2) / 2, not pooled 0.55
    assert table.loc["Presentation", "expected_I"] == "High"
