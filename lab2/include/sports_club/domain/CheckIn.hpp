#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/Member.hpp"

#include <algorithm>
#include <cmath>
#include <deque>
#include <numeric>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace sports_club {

struct CheckIn {
    Member* member{nullptr};
    int day{0};
    int minute{0};

    bool within_hours(int opening, int closing) const { return member != nullptr && minute >= opening && minute < closing; }
    bool same_day(int requested_day) const { return member != nullptr && day == requested_day; }
};

}  // namespace sports_club
