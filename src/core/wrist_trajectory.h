#pragma once

#include <optional>
#include <string>
#include <vector>

namespace egocut {

// Per-frame MediaPipe wrist + thumb_tip + index_tip samples.
//
// Currently sourced from an offline preprocessing pass (see
// tools/extract_wrist.py). On-device deployment will replace the
// CSV loader with an inline MediaPipe inference call.
class WristTrajectory {
public:
    struct Sample {
        int    frame_index;
        double t_sec;
        float  wrist_x_px,  wrist_y_px;
        float  thumb_x_px,  thumb_y_px;
        float  index_x_px,  index_y_px;
        char   handedness;        // 'L' or 'R'
        float  handedness_conf;   // [0, 1]
    };

    // Load samples from a precomputed CSV. The CSV is produced by the
    // offline MediaPipe extraction tool; schema is documented in
    // tools/extract_wrist.py.
    bool loadCSV(const std::string& path,
                 int frame_width_px,
                 int frame_height_px);

    // Closest sample to `frame_index` for the requested handedness.
    // Returns nullopt if no sample is within tolerance.
    std::optional<Sample>
    atFrame(int frame_index, char handedness_filter) const;

    std::size_t size() const noexcept;

private:
    std::vector<Sample> samples_;
};

}  // namespace egocut
