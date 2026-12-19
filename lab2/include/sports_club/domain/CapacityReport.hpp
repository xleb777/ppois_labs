#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/Facility.hpp"

#include <algorithm>
#include <cmath>
#include <deque>
#include <numeric>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace sports_club {

struct CapacityReport {
    Facility* facility{nullptr};

    double utilization() const { return facility == nullptr ? 0.0 : facility->utilization_percent(); }
    int available_places() const { return facility == nullptr ? 0 : std::max(0, facility->capacity - facility->occupancy); }
};

}  // namespace sports_club
