# Evaluation Protocol

## Ground truth

Per-video, three sources of ground truth are used:

1. **Manual frame-by-frame stroke annotation.** Watch the video at 0.5x speed and mark the frame index of each blade-board contact moment. This is the canonical reference. Format is documented in [`../eval/ground_truth.md`](../eval/ground_truth.md).

2. **Audio impact transients.** A blade-on-board contact produces a sharp audio click. Cross-checking annotated frames against audio-energy spikes catches missed or mis-marked frames.

3. **Board lock annotation.** A user-traced quadrilateral identifying the cutting board in a representative frame, used to validate the percentile gate against an explicit board surface.

## Metrics

Per-video metrics computed by [`../eval/compute_metrics.py`](../eval/compute_metrics.py):

| Metric            | Definition                                                                |
| ----------------- | ------------------------------------------------------------------------- |
| Stroke recall     | Fraction of annotated strokes detected within +/- 3 frames.               |
| Stroke precision  | Fraction of detected strokes that fall within +/- 3 frames of annotation. |
| Burst-level F1    | Precision and recall over chopping bursts rather than individual strokes. |
| Onset latency     | Median frame delay between annotated burst onset and first detection.    |

Burst-level F1 credits detectors that find the right region with slightly wrong counts, which is the realistic failure mode for an in-the-wild deployment.

## Cross-camera evaluation

Two capture regimes are evaluated separately:

- 30 fps capture (typical home video).
- 60 fps capture (controlled studio footage).

Mixing the two without re-converting rolling-window lengths from seconds to frames produces misleading regression numbers. The pipeline expresses all windows in seconds internally, but evaluators are encouraged to report the two regimes side-by-side rather than as a pooled aggregate.

## Camera-anywhere evaluation

Recording camera angle (top-down, side-angle, handheld) should be logged for each video in the ground-truth file. Final metrics should be reported stratified by angle. A drop in recall on side-angle compared to top-down is the canonical regression test for re-introducing top-down preconditions.
