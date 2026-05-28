# Architecture

## Module overview

```
                       VIDEO STREAM
                            |
                            v
   +--------------------------------------------------+
   |               EgoCut Pipeline                    |
   |                                                  |
   |   WristTrajectory  <-- offline MediaPipe CSV     |
   |          |                                       |
   |          v                                       |
   |   BladeLocalizer   <-- intermittent YOLO knife   |
   |          |                                       |
   |          v                                       |
   |   StrokeDetector                                 |
   |          |                                       |
   |          v                                       |
   |   Dense reward features (per-stroke, per-frame)  |
   +--------------------------------------------------+
                            |
                            v
                   DOWNSTREAM CONSUMERS
              (skill scorer, active learning)
```

## Module responsibilities

**WristTrajectory** loads precomputed MediaPipe samples and provides per-frame lookup with handedness filtering. Schema is the CSV format produced by [`tools/extract_wrist.py`](../tools/extract_wrist.py).

**BladeLocalizer** consumes intermittent YOLO detections and the current wrist landmark. It learns a wrist-to-blade-tip offset from the first few detections, then carries blade-tip prediction through the long stretches of frames where YOLO confidence is low. Orientation is smoothed on SO(2) to avoid wrap-around at +/- pi.

**StrokeDetector** consumes blade-tip predictions and emits confirmed stroke events through the multi-feature gate described in [`method.md`](method.md). The output is a stream of events; each event carries the per-stroke dense-reward feature snapshot.

**Pipeline** orchestrates the modules and exposes a single-frame push interface to the caller. Configuration is loaded from an ingredient profile under [`../configs/ingredients/`](../configs/ingredients/).

## Data flow

Two-pass offline mode (current):

1. Run MediaPipe over the video, write a wrist CSV.
2. Run the main pipeline with `--video` and `--wrist-csv`, emit a per-frame stroke log.
3. Optionally render an overlay video from the log via [`tools/visualize_overlay.py`](../tools/visualize_overlay.py).

Single-pass on-device mode (target):

1. MediaPipe runs inline as part of the main pipeline, the offline pass is dropped.

## Resolution handling

Encoders frequently pad 1920x1080 to 1920x1088 to satisfy macroblock alignment. The pipeline reads the actual processed frame dimensions from the decoded buffer rather than from the file metadata. All pixel thresholds in ingredient profiles are expressed in pixels-per-1080p-height and rescaled by the actual frame height at load time.

## Frame-rate handling

The corpus contains both 30 fps (most home video) and 60 fps (controlled capture) regimes. Rolling-window lengths in the stroke detector are expressed in seconds and converted to frames at load time, so the same config produces equivalent behavior across regimes without retuning.
