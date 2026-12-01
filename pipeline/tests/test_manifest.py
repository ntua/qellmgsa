import pandas as pd

from saai.manifest import build

CODE = "namespace Model { class M {}; }\nnamespace View { class V { Model::M* m; }; }\n"


def test_manifest_writes_one_header_per_run(tmp_path):
    dataset = tmp_path / "runs.csv.gz"
    pd.DataFrame([
        {"id": i, "project": "DCC", "architecture": "mvc", "model": "gpt5.2", "model_class": "proprietary",
         "prompt_type": "frnfr", "temperature": 0.0, "run_index": i, "prompt_id": "P01", "response": "",
         "cpp_code": CODE}
        for i in (1, 2)
    ]).to_csv(dataset, index=False)
    manifest = build(str(dataset), str(tmp_path / "work"))
    assert list(manifest["id"]) == [1, 2]
    assert list(manifest["condition"]) == ["DCC|mvc|gpt5.2|frnfr|T0.0"] * 2
    assert (tmp_path / "work" / "headers" / "2.hpp").read_text() == CODE
