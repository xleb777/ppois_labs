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

struct Facility {
    std::string name;
    int capacity{0};
    int occupancy{0};
    bool closed{false};

    void admit() {
        if (closed || occupancy >= capacity) throw ResourceUnavailableException("Объект недоступен для посещения");
        ++occupancy;
    }
    void release() {
        if (occupancy <= 0) throw ValidationException("В помещении нет посетителей");
        --occupancy;
    }
    double utilization_percent() const { return capacity <= 0 ? 0.0 : 100.0 * occupancy / capacity; }
};

}  // namespace sports_club
