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

struct Sport {
    std::string name;
    int min_players{1};
    int max_players{1};

    bool accepts_team_size(int count) const { return count >= min_players && count <= max_players; }
    int recommended_capacity(int teams) const { return teams > 0 ? teams * max_players : 0; }
};

}  // namespace sports_club
