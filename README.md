# EgoCut

**Wrist-Anchored Blade Localization and Dense Reward Scoring from Egocentric Cooking Video**

[Demo videos →](https://cookcredit.com)

---

## Abstract

EgoCut extracts dense, frame-level reward signals from egocentric cooking video, turning a single phone camera into a kinematic measurement device for fine-motor skill assessment. The technical contribution is a wrist-anchored blade localizer that bootstraps from intermittent YOLO knife detections and carries blade-tip prediction through occlusion via MediaPipe hand-pose anchoring, removing the need for a calibrated camera or a fixed top-down view. A kinematic-pattern stroke detector then emits dense scoring features (stroke count, period, amplitude, board-impact recoil) that drive downstream skill assessment and active-learning sample selection.

## Why this is hard

Kitchen-skill measurement from in-the-wild video is a poorly-served problem. Existing computer-vision systems for cooking video either (a) require studio capture — fixed top-down camera, controlled lighting, calibrated workspace — or (b) extract coarse event labels (chop, saute, plate) without per-stroke kinematic detail. Neither serves real-time, on-device, in-the-wild skill measurement.

EgoCut targets the actual capture context: a phone held or propped at any angle, in any kitchen, without setup or calibration. The output is continuous per-stroke reward signals dense enough to power an active-learning flywheel — low-confidence frames recorded on-device, training off-device, improved models redeployed.

## Method overview

1. **Egocentric capture.** Single RGB stream from a handheld or propped phone, no calibration assumed.
2. **Wrist-anchored blade localization.** Intermittent YOLO knife detections seed a learned wrist-to-blade-tip offset and an SO(2)-smoothed blade orientation. MediaPipe wrist landmarks then carry the blade-tip prediction frame-to-frame through occlusion, motion blur, and low-confidence regions.
3. **Kinematic stroke detection.** Stroke events are confirmed by a multi-feature gate: adaptive percentile (board-plane proxy without calibration), impact-recoil signature (integrated post-peak velocity), and rhythmic-burst confirmation with delayed candidate flushing.
4. **Dense reward scoring.** Per-stroke continuous features (period, amplitude, contact angle, peak depth, impact-recoil magnitude) feed a composite skill score emitted at frame rate.

Details in [`docs/method.md`](docs/method.md). Architecture in [`docs/architecture.md`](docs/architecture.md). Evaluation protocol in [`docs/evaluation.md`](docs/evaluation.md).

## Repository layout

```
egocut/
├── src/core/         C++ pipeline interfaces (blade localizer, stroke detector)
├── tools/            Python utilities (MediaPipe extraction, signal analysis, overlay)
├── configs/          Per-ingredient scoring profiles
├── docs/             Method documentation
└── eval/             Evaluation scripts and ground-truth format
```

This repository documents the architecture and exposes the public interfaces of the pipeline. The reference implementation, trained model weights, and labeled benchmarks are released selectively.

## Installation

```bash
git clone https://github.com/termias19/egocut
cd egocut
# Reference implementation forthcoming.
```

Runtime dependencies: OpenCV 4.x, ONNX Runtime, MediaPipe (Python), C++17 compiler.

## Quick start

```bash
# Extract MediaPipe wrist trajectory from a video (offline preprocessing).
python tools/extract_wrist.py --video clip.mp4 --out wrist.csv

# Inspect the wrist signal and detector behavior offline.
python tools/analyze_signal.py --csv wrist.csv
```

A reference C++ binary that consumes the wrist CSV and emits per-frame stroke events is forthcoming. The expected interface is documented in [`src/core/pipeline.h`](src/core/pipeline.h).

## Citation

```bibtex
@misc{assefa2026egocut,
  title  = {{EgoCut}: Wrist-Anchored Blade Localization and Dense Reward Scoring from Egocentric Cooking Video},
  author = {Assefa, Ermias},
  year   = {2026},
  url    = {https://github.com/termias19/egocut}
}
```

## License

[MIT](LICENSE).

## Acknowledgments

Live demos and product context: [cookcredit.com](https://cookcredit.com).
