# `src/core/` — C++ pipeline interfaces

This directory contains the public C++ interfaces for the EgoCut pipeline. Implementation sources are released selectively; the headers here document the contract.

| Header                  | Module                                                          |
| ----------------------- | --------------------------------------------------------------- |
| `pipeline.h`            | Top-level orchestrator, single-frame interface to the caller.   |
| `blade_localizer.h`     | Wrist-anchored blade-tip prediction (the novel contribution).   |
| `stroke_detector.h`     | Kinematic stroke detection with multi-feature gating.           |
| `wrist_trajectory.h`    | Per-frame MediaPipe sample lookup with handedness filtering.    |

See [`../../docs/architecture.md`](../../docs/architecture.md) for data flow between modules.
