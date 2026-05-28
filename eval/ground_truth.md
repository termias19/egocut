# Ground-Truth Annotation Format

Per-video ground truth is stored as JSON. One file per video.

```json
{
  "video":               "example_chop.mp4",
  "fps":                 30,
  "resolution_px":       [998, 714],
  "camera_angle":        "top-down",
  "ingredient":          "onion",
  "annotator":           "Ermias Assefa",
  "annotation_date":     "2026-05-27",
  "chopping_windows": [
    { "start_sec": 11.0, "end_sec": 15.0, "n_strokes": 5 }
  ],
  "stroke_frames": [
    { "frame": 348, "t_sec": 11.60, "confidence": "high",
      "notes": "First confirmed chop, full amplitude." },
    { "frame": 379, "t_sec": 12.63, "confidence": "high" },
    { "frame": 405, "t_sec": 13.50, "confidence": "high" },
    { "frame": 429, "t_sec": 14.30, "confidence": "high" },
    { "frame": 451, "t_sec": 15.03, "confidence": "medium",
      "notes": "Last stroke partially occluded." }
  ]
}
```

## Field reference

| Field              | Meaning                                                              |
| ------------------ | -------------------------------------------------------------------- |
| `video`            | Filename of the source video, relative to the ground-truth file.     |
| `fps`              | Frame rate of the source video.                                      |
| `resolution_px`    | Actual decoded frame dimensions (may differ from file metadata).     |
| `camera_angle`     | One of `top-down`, `side-angle`, `handheld`. Used for stratification.|
| `ingredient`       | Matches a profile name in `configs/ingredients/`.                    |
| `chopping_windows` | Coarse-grained regions where chopping happens.                       |
| `stroke_frames`    | Per-stroke annotations with frame index and confidence.              |

## Confidence levels

| Level    | Meaning                                                                |
| -------- | ---------------------------------------------------------------------- |
| `high`   | Clear visual evidence of blade-board contact, audio click present.     |
| `medium` | Blade reaches the board plane but contact is occluded or audio is ambiguous. |
| `low`    | Possible stroke, included for completeness, excluded from precision/recall.  |

## Annotation procedure

1. Watch the video at 0.5x speed once for chopping-window identification.
2. Re-watch each window frame-by-frame, marking contact frames.
3. Listen pass: confirm audio transients align with marked frames. Adjust where they do not.
4. Save as JSON; one file per video, named to match the video filename.
