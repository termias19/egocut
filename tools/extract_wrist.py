#!/usr/bin/env python3
"""Extract per-frame MediaPipe Hands landmarks from a video.

Output schema (one row per detected hand per frame):

    frame_index, t_sec, hand_index,
    wrist_x_norm, wrist_y_norm,
    thumb_x_norm, thumb_y_norm,
    index_x_norm, index_y_norm,
    handedness, handedness_conf

Coordinates are normalized to [0, 1] in image space. The downstream
pipeline scales by the actual processed frame resolution at load time,
which may differ from nominal video resolution by a few pixels due to
encoder padding (1920x1088 instead of 1920x1080 is common).
"""

import argparse
from pathlib import Path


def extract(video_path: Path, out_csv: Path) -> int:
    """Run MediaPipe Hands frame-by-frame, write rows to `out_csv`.

    Returns the number of rows written.
    """
    raise NotImplementedError("Reference implementation forthcoming.")


def main() -> None:
    parser = argparse.ArgumentParser(description=__doc__.splitlines()[0])
    parser.add_argument("--video", required=True, type=Path,
                        help="Input video file.")
    parser.add_argument("--out", required=True, type=Path,
                        help="Output CSV path.")
    args = parser.parse_args()
    n = extract(args.video, args.out)
    print(f"wrote {n} rows to {args.out}")


if __name__ == "__main__":
    main()
