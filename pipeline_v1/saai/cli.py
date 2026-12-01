"""Command line: analyse one header and print graph, metrics and verdict as JSON."""

from __future__ import annotations

import argparse
import json

from .conformance import check
from .extract import extract_file
from .metrics import namespace_metrics


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("header")
    parser.add_argument("--style", required=True, choices=["3tier", "client-server", "mvc", "microservices"])
    parser.add_argument("--allow-extra-namespaces", action="store_true")
    args = parser.parse_args()

    graph = extract_file(args.header)
    options = {} if args.style == "microservices" else {
        "allow_extra_namespaces": args.allow_extra_namespaces,
    }
    print(json.dumps({
        "graph": graph,
        "metrics": namespace_metrics(graph),
        "conformance": check(graph, args.style, **options),
    }, indent=2, ensure_ascii=False))


if __name__ == "__main__":
    main()
