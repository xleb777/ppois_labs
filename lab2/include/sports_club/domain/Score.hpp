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

struct Score {
    int home_points{0};
    int away_points{0};
    int penalties{0};

    void award_home(int points) { if (points < 0) throw ValidationException("Очки не могут быть отрицательными"); home_points += points; }
    void award_away(int points) { if (points < 0) throw ValidationException("Очки не могут быть отрицательными"); away_points += points; }
    std::string outcome() const { return home_points == away_points ? "draw" : (home_points > away_points ? "home" : "away"); }
};

}  // namespace sports_club
