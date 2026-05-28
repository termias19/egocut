#!/usr/bin/env python3
"""Compute stroke recall, precision, burst-level F1, and onset latency
from a detector log and a ground-truth annotation file.

    compute_metrics.py --log run.log --gt ground_truth.json
"""

import argparse
import json
from pathlib import Path


def load_detections(log_path: Path) -> list:
    """Parse confirmed stroke events from a pipeline log."""
    raise NotImplementedError("Reference implementation forthcoming.")


def load_ground_truth(gt_path: Path) -> dict:
    """Load annotated stroke frames and chopping windows from `gt_path`."""
    raise NotImplementedError("Reference implementation forthcoming.")


def compute_recall_precision(detections: list,
                             ground_truth: dict,
                             tolerance_frames: int = 3) -> dict:
    """Match detections against ground-truth strokes within +/- tolerance
    frames. Returns recall, precision, F1, and per-stroke match details.
    """
    raise NotImplementedError("Reference implementation forthcoming.")


def compute_burst_f1(detections: list, ground_truth: dict) -> dict:
    """Match detected and annotated chopping bursts, return burst-level
    precision, recall, and F1.
    """
    raise NotImplementedError("Reference implementation forthcoming.")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--log",       required=True, type=Path)
    parser.add_argument("--gt",        required=True, type=Path)
    parser.add_argument("--tolerance", type=int, default=3,
                        help="Match tolerance in frames (default 3).")
    args = parser.parse_args()

    det = load_detections(args.log)
    gt  = load_ground_truth(args.gt)

    out = {
        "stroke":       compute_recall_precision(det, gt, args.tolerance),
        "burst":        compute_burst_f1(det, gt),
        "n_detections": len(det),
        "n_ground_truth_strokes": len(gt.get("stroke_frames", [])),
    }
    print(json.dumps(out, indent=2))


if __name__ == "__main__":
    main()
