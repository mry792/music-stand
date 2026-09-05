#pragma once

#include <vector>

#include "music_stand/Stroke.hpp"

namespace music_stand {
struct Annotations {
    std::vector<Stroke> strokes;
};
}  // namespace music_stand
