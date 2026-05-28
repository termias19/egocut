#pragma once

#include <cstdint>
#include <deque>
#include <optional>

namespace egocut {

// Wrist-anchored blade localizer.
//
// Bootstraps a learned offset from the cook's wrist (MediaPipe) to the
// blade tip from intermittent YOLO knife detections, then carries blade
// tip prediction through frames where YOLO confidence is low or the
// knife is occluded.
//
// Output is a per-frame blade-tip prediction in pixel coordinates and a
// rolling estimate of the blade orientation in image space, smoothed on
// the unit circle (SO(2)) to avoid wrap-around discontinuities at +/- pi.
class BladeLocalizer {
public:
    struct Detection {
        float cx, cy;   // bbox center, image pixels
        float w, h;     // bbox dimensions, pixels
        float conf;     // detector confidence in [0, 1]
    };

    struct Prediction {
        float x, y;             // blade tip, image pixels
        float angle_rad;        // image-plane blade orientation
        bool  from_detection;   // true if seeded by YOLO this frame
        float seed_distance;    // pixels from wrist to predicted tip
    };

    struct Config {
        int   seed_min_detections   = 2;
        float seed_max_offset_drift = 0.25f;  // fraction of frame width
        float so2_smoothing_alpha   = 0.15f;
        int   carryover_max_frames  = 30;
    };

    explicit BladeLocalizer(const Config& cfg = {});

    // Provide a fresh YOLO detection. Updates the learned offset.
    void observe(const Detection& det,
                 float wrist_x, float wrist_y,
                 int frame_index);

    // Predict blade tip from the current wrist position. Returns nullopt
    // if the localizer has not yet been seeded.
    std::optional<Prediction>
    predict(float wrist_x, float wrist_y, int frame_index) const;

    bool seeded() const noexcept;

private:
    Config cfg_;
    // Learned wrist-to-tip offset and SO(2)-smoothed blade angle.
    // Held as polar coordinates relative to the wrist landmark.
    bool   seeded_       = false;
    float  offset_r_     = 0.0f;   // pixel distance
    float  offset_theta_ = 0.0f;   // radians, relative to wrist
    float  blade_angle_  = 0.0f;   // image-plane angle, radians
    int    last_seed_frame_ = -1;
    std::deque<Detection> recent_;
};

}  // namespace egocut
