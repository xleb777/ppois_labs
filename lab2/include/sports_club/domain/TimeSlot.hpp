#pragma once

#include "sports_club/exceptions.hpp"

#include <algorithm>
#include <cmath>
#include <deque>
#include <numeric>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace sports_club {

struct TimeSlot {
    int start_minute{0};
    int end_minute{0};
    int day{0};

    bool valid() const { return start_minute >= 0 && end_minute > start_minute && end_minute <= 1440; }
    bool overlaps(const TimeSlot& other) const {
        return day == other.day && start_minute < other.end_minute && other.start_minute < end_minute;
    }
};

}  // namespace sports_club
