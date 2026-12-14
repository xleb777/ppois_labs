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

struct Athlete {
    int id{0};
    std::string name;
    int age{0};
    double score{0.0};
    bool active{true};

    void record_result(double points) {
        if (!active || points < 0.0) throw ValidationException("Результат нельзя добавить спортсмену");
        score += points;
    }
    void retire() { active = false; }
};

}  // namespace sports_club
