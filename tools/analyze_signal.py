#!/usr/bin/env python3
"""Replay a wrist-trajectory CSV through several stroke-detector
configurations and report a per-config rejection-reason histogram.

Intended for offline tuning of stroke-detector thresholds without
rerunning the full C++ pipeline. The wrist CSV format is documented in
`extract_wrist.py`.
"""

import argparse
import json
from pathlib import Path


def analyze(csv_path: Path) -> dict:
    """Load the wrist CSV and replay the signal through a small grid of
    stroke-detector configurations. Returns a dict keyed by config name,
    with detection counts and per-stage rejection histograms.
    """
    raise NotImplementedError("Reference implementation forthcoming.")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--csv", required=True, type=Path,
                        help="Wrist CSV (output of extract_wrist.py).")
    args = parser.parse_args()
    print(json.dumps(analyze(args.csv), indent=2))


if __name__ == "__main__":
    main()
