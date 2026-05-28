# `configs/` — Per-ingredient scoring profiles

Each ingredient has a separate JSON profile that the pipeline loads at startup. Profiles set the expected stroke kinematics (amplitude, interval, contact angle) and the scoring weights used by the composite skill score.

Profile schema (illustrated in [`ingredients/onion.json`](ingredients/onion.json)):

```jsonc
{
  "ingredient": "<name>",
  "target_piece_size_mm": 6.0,
  "stroke": {
    "min_amplitude_px_per_1080p": 25,
    "min_interval_sec": 0.30,
    "max_interval_sec": 2.50,
    "expected_angle_deg": { "min": 15, "max": 80 }
  },
  "scoring_weights": {
    "consistency": 0.40,
    "rhythm":      0.30,
    "control":     0.30
  }
}
```

Stroke thresholds are expressed in pixels-per-1080p-height; the pipeline rescales them to the actual processed frame height at load time, which is robust to common 1920x1080 -> 1920x1088 encoder padding.
