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

struct Member {
    int id{0};
    std::string name;
    std::string email;
    bool active{true};
    int loyalty_points{0};

    void activate() { active = true; }
    void deactivate() { active = false; }
    void add_points(int points) {
        if (points <= 0) throw ValidationException("Количество баллов должно быть положительным");
        loyalty_points += points;
    }
};

}  // namespace sports_club
