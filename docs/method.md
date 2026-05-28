# Method

## Problem statement

Continuous, frame-level skill measurement from egocentric cooking video, without the constraints of studio capture (fixed top-down camera, controlled lighting, calibrated workspace). The output is a dense per-stroke reward signal suitable for downstream skill assessment and for selecting low-confidence frames for active learning.

## Pipeline

### 1. Egocentric capture

A single RGB stream from a handheld or propped phone, 30 or 60 fps, typically 1080p or 720p. No calibration step. No assumption about camera angle. The capture context is the actual product context — a phone in a real kitchen, propped against a backsplash or held by the cook between bites.

### 2. Hand-pose extraction (currently offline)

MediaPipe Hands runs as a separate pass over the video, producing per-frame wrist, thumb-tip, and index-tip pixel coordinates with handedness labels. The two-pass split is a deployment convenience; on-device deployment runs MediaPipe inline as part of the main pipeline.

### 3. Wrist-anchored blade localization

A YOLO knife detector provides intermittent ground-truth blade bounding boxes. From the first few detections, the pipeline estimates a wrist-to-blade-tip offset in image space, expressed in polar form (distance and angle) relative to the wrist landmark. The blade orientation is smoothed on the unit circle (SO(2)) to avoid wrap-around discontinuities at +/- pi when the blade tip swings around the wrist during a stroke.

On frames where YOLO confidence is below threshold — the majority of frames in unconstrained capture — the blade tip is predicted by applying the learned offset to the current MediaPipe wrist landmark. This decouples blade localization from continuous knife visibility, which is the load-bearing trick that enables in-the-wild capture: the knife disappears into the cook's hand, gets motion-blurred, falls outside the detector's confident range, and the pipeline keeps tracking through all of it.

The thumb-tip landmark is used in preference to the index-tip for the wrist-to-blade-tip vector. Empirically the thumb sits more stably along the blade spine across the rotational variation present in genuine knife grips.

### 4. Stroke detection

A stroke event is identified at a peak in the predicted blade-tip Y-trajectory (highest pixel Y = lowest screen position = board-contact moment). The peak must survive a three-feature gate:

**Adaptive percentile gate.** The peak Y must exceed the rolling P-th percentile (default 90) of the previous N seconds (default 5) of blade-Y observations. This acts as a board-plane proxy: real chops reach the deepest position the blade has visited recently; mid-air repositioning peaks at a higher screen position because the blade does not descend all the way to the board.

This gate requires no explicit board calibration and is robust to changing camera angles. Because it is expressed as a percentile of recent observations rather than an absolute Y-coordinate, it self-adapts to camera repositioning between strokes.

**Impact-recoil signature.** The integrated post-peak velocity over the next 3 frames must be positive and exceed a kinematic threshold. A real board contact produces elastic recoil — the blade bounces off the board surface with a sharp positive velocity. A mid-air turnaround does not; the blade simply reverses direction smoothly. This is the cleanest physical signature of board contact independent of camera angle.

**Rhythmic burst confirmation.** Candidate peaks buffer until they form a rhythmic sequence with consistent inter-peak intervals (CV less than 0.35) and amplitudes (CV less than 0.55). The entire buffer flushes as confirmed strokes on stabilization. Bursts are separated by a 2-second inter-burst gap; a new burst starts fresh.

The three gates are intentionally complementary. The percentile gate filters depth; the recoil gate filters dynamics; the rhythm gate filters isolated noise. Each captures a different physical fact about chopping that does not also describe repositioning, food adjustment, or hand gestures.

### 5. Dense reward features

Per-stroke continuous features emitted at frame rate:

| Feature                | Definition                                                                  |
| ---------------------- | --------------------------------------------------------------------------- |
| Stroke count           | Cumulative confirmed strokes since pipeline start.                          |
| Inter-stroke interval  | Seconds between confirmed strokes; rolling median and CV.                   |
| Amplitude              | Vertical excursion of the blade tip; rolling median and CV.                 |
| Contact angle          | Image-plane blade orientation at the peak.                                  |
| Peak depth percentile  | Where the peak Y falls in the rolling Y distribution.                       |
| Impact-recoil magnitude| Integrated post-peak velocity over the recoil window.                       |
| Blade-wrist correlation| Rolling correlation between wrist Y and predicted blade Y (sanity check).   |

These features feed a composite skill score computed online and emitted at frame rate, suitable both for instantaneous user feedback and for active-learning sample selection.

## Design notes

**Why not train an end-to-end CNN.** A CNN trained on the current corpus would inherit the corpus's biases: a single cook, a small number of camera angles, one kitchen. Hand-engineered kinematic gates are reproducible across angles and let the labeled corpus grow before models are trained on it.

**Why not require board calibration.** Camera-anywhere is a non-negotiable product premise. Any gate that depends on a calibrated board quadrilateral collapses the first time the camera is held instead of propped.

**Why not require audio.** Audio impact transients are the cleanest physical signature of board contact and a natural next step, but they require extraction and sync infrastructure that adds capture-side cost. The percentile and recoil gates obtain most of the discriminative power from visual signal alone.
