"""Write one header file per run and the manifest that the batch analysis reads.

Input is the dataset `runs.csv.gz` (one row per run, with its C++ code).
Output in <out_dir>:
  headers/<id>.hpp  the C++ header of each run
  manifest.csv      one row per run: its conditions, a checksum of the code,
                    and the path of its header
"""

from __future__ import annotations

import argparse
import csv
import hashlib
import os
import sys

import pandas as pd

COLUMNS = [
    "id", "project", "architecture", "model", "model_class", "prompt_type", "temperature",
    "condition", "run_index", "cpp_sha1", "header_path",
]


def build(dataset: str, out_dir: str) -> pd.DataFrame:
    csv.field_size_limit(sys.maxsize)
    df = pd.read_csv(dataset, engine="python", usecols=[c for c in COLUMNS if c not in
                                                          ("condition", "cpp_sha1", "header_path")] + ["cpp_code"])
    df["cpp_code"] = df["cpp_code"].fillna("")
    df["condition"] = (
        df["project"] + "|" + df["architecture"] + "|" + df["model"] + "|" + df["prompt_type"]
        + "|T" + df["temperature"].map(lambda t: f"{t:.1f}")
    )
    df["cpp_sha1"] = df["cpp_code"].map(lambda code: hashlib.sha1(code.encode("utf-8")).hexdigest())

    headers_dir = os.path.join(out_dir, "headers")
    os.makedirs(headers_dir, exist_ok=True)
    paths = []
    for run_id, code in zip(df["id"], df["cpp_code"]):
        path = os.path.join(headers_dir, f"{run_id}.hpp")
        with open(path, "w", encoding="utf-8") as fh:
            fh.write(code)
        paths.append(path)
    df["header_path"] = paths

    manifest = df.sort_values("id")[COLUMNS]
    manifest.to_csv(os.path.join(out_dir, "manifest.csv"), index=False)
    return manifest


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("dataset", help="runs.csv.gz")
    parser.add_argument("out_dir", help="directory for headers/ and manifest.csv")
    args = parser.parse_args()
    manifest = build(args.dataset, args.out_dir)
    print(f"{len(manifest)} runs -> {args.out_dir}")


if __name__ == "__main__":
    main()
