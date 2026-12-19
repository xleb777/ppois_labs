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

struct Referee {
    std::string name;
    int certification_level{1};
    int matches_officiated{0};

    bool eligible_for(int required_level) const { return certification_level >= required_level; }
    void officiate() { ++matches_officiated; }
};

}  // namespace sports_club
