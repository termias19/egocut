#pragma once

#include <optional>
#include <string>

#include "blade_localizer.h"
#include "stroke_detector.h"
#include "wrist_trajectory.h"

namespace egocut {

// Top-level pipeline orchestrator.
//
// Consumes a video stream and an offline-extracted MediaPipe wrist
// trajectory, emits per-frame stroke events and dense reward features.
//
// Designed for single-frame push semantics so it can run inline in a
// real-time capture loop on-device.
class Pipeline {
public:
    struct Config {
        // YOLO knife detector
        float       yolo_conf_threshold      = 0.6f;
        int         yolo_input_size          = 640;
        std::string yolo_weights_path;

        // Hand-pose source
        std::string wrist_csv_path;
        char        knife_hand               = 'R';   // 'L' or 'R'

        // Stroke detection
        int         countdown_seconds        = 2;
        float       percentile_window_sec    = 5.0f;
        float       percentile_threshold     = 0.90f;
        int         impact_recoil_frames     = 3;
        int         regularity_min_burst     = 4;
        float       regularity_max_interval_cv = 0.35f;
        float       regularity_max_amp_cv     = 0.55f;

        // Ingredient profile (configs/ingredients/*.json)
        std::string ingredient_profile_path;
    };

    explicit Pipeline(const Config& cfg);
    ~Pipeline();

    // Push a new RGB frame. Returns the stroke event emitted on this
    // frame, if any.
    std::optional<StrokeDetector::Event>
    processFrame(const std::uint8_t* rgb,
                 int width, int height,
                 int frame_index, double t_sec);

    // Cumulative stroke count since pipeline start.
    int strokeCount() const noexcept;

    // Snapshot of current dense reward features.
    struct Features {
        int   n_strokes;
        float median_interval_sec;
        float median_amplitude_px;
        float interval_cv;
        float amplitude_cv;
        float last_impact_recoil;
        float blade_wrist_corr;
    };
    Features features() const noexcept;

private:
    Config           cfg_;
    BladeLocalizer   localizer_;
    StrokeDetector   detector_;
    WristTrajectory  wrist_;
};

}  // namespace egocut
