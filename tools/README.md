# `tools/` — Python utilities

Offline analysis and preprocessing scripts that complement the C++ pipeline in [`../src/core/`](../src/core).

| Script                 | Purpose                                                  |
| ---------------------- | -------------------------------------------------------- |
| `extract_wrist.py`     | Run MediaPipe Hands on a video, write a per-frame CSV.   |
| `analyze_signal.py`    | Replay a wrist CSV through stroke-detector configs.      |
| `visualize_overlay.py` | Render an overlay video from a detector log + wrist CSV. |

All scripts are stand-alone CLI tools; pass `--help` for usage. Schemas for the wrist CSV and detector log are documented inline in each script.
