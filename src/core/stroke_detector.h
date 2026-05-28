#pragma once

#include <deque>
#include <optional>

namespace egocut {

// Kinematic stroke detector.
//
// Operates on the per-frame blade-tip Y trajectory produced by
// BladeLocalizer. A stroke is identified at a Y-peak (highest pixel Y =
// lowest screen position = board-contact moment) that survives a
// multi-feature gate:
//
//   1. Adaptive percentile gate. Peak Y must exceed the rolling
//      Pth-percentile of recent blade-Y observations (board-plane proxy,
//      no calibration required).
//   2. Impact-recoil signature. Integrated post-peak velocity must
//      exceed a kinematic threshold consistent with elastic recoil from
//      the board, distinguishing impact from smooth turnaround.
//   3. Rhythmic burst confirmation. Candidate peaks buffer until they
//      form a rhythmic sequence with low interval and amplitude CVs.
//      The entire buffer flushes as confirmed strokes on stabilization.
class StrokeDetector {
public:
    struct Event {
        int    peak_frame;
        double peak_t_sec;
        float  peak_y_px;
        float  amplitude_px;
        float  interval_sec;
        float  impact_recoil;
        float  contact_angle_rad;
        float  depth_percentile;
    };

    struct Config {
        int   peak_half_window         = 3;
        float min_amplitude_px         = 25.0f;
        int   min_gap_frames           = 9;
        // Adaptive percentile gate
        float percentile_window_sec    = 5.0f;
        float percentile_threshold     = 0.90f;
        // Impact-recoil
        int   recoil_window_frames     = 3;
        float min_recoil_px_per_frame  = 4.0f;
        // Rhythmic-burst confirmation
        int   regularity_min_burst     = 4;
        float regularity_max_interval_cv = 0.35f;
        float regularity_max_amp_cv     = 0.55f;
        float burst_gap_sec            = 2.0f;
    };

    explicit StrokeDetector(const Config& cfg = {});

    // Push a new blade-Y observation. Returns a confirmed stroke event
    // when the burst-confirmation buffer flushes.
    std::optional<Event>
    update(float blade_y_px,
           float blade_angle_rad,
           int   frame_index,
           double t_sec);

    int count() const noexcept;

private:
    struct Candidate {
        int    frame;
        double t_sec;
        float  y_px;
        float  amplitude_px;
        float  contact_angle_rad;
        float  impact_recoil;
    };

    Config              cfg_;
    std::deque<Candidate> candidates_;
    std::deque<float>     y_history_;       // for strict-max test
    std::deque<float>     percentile_buf_;  // rolling percentile gate
    int                   last_stroke_frame_ = -1000000;
    int                   n_strokes_         = 0;
};

}  // namespace egocut
