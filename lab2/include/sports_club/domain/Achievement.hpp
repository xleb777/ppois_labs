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

struct Achievement {
    std::string title;
    int target{0};
    int progress{0};
    bool unlocked{false};

    void advance(int amount) {
        if (amount < 0) throw ValidationException("Прогресс не может уменьшаться");
        progress += amount;
        unlocked = progress >= target;
    }
    void reset() { progress = 0; unlocked = false; }
};

}  // namespace sports_club
