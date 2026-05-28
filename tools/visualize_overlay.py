#!/usr/bin/env python3
"""Render an overlay video from a detector log and a wrist CSV.

The overlay draws, frame by frame:
- the predicted blade-tip trajectory (BladeLocalizer output)
- detected stroke events as on-frame markers with a fading tail
- the MediaPipe hand landmarks used as the wrist anchor
- a rolling depth-percentile band (the adaptive percentile gate)

Used as a qualitative diagnostic; not a substitute for the quantitative
metrics in `eval/compute_metrics.py`.
"""

import argparse
from pathlib import Path


def render(video: Path, log: Path, wrist_csv: Path, out: Path) -> None:
    """Render overlays onto `video` using the events in `log` and the
    landmarks in `wrist_csv`, writing the result to `out`.
    """
    raise NotImplementedError("Reference implementation forthcoming.")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--video",     required=True, type=Path)
    parser.add_argument("--log",       required=True, type=Path)
    parser.add_argument("--wrist-csv", required=True, type=Path)
    parser.add_argument("--out",       required=True, type=Path)
    args = parser.parse_args()
    render(args.video, args.log, args.wrist_csv, args.out)


if __name__ == "__main__":
    main()
