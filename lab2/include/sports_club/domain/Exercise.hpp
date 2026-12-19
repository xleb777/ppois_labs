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

struct Exercise {
    std::string name;
    int sets{0};
    int repetitions{0};
    double weight_kg{0.0};

    double volume_kg() const { return sets * repetitions * weight_kg; }
    void increase_weight(double delta) {
        if (delta <= 0.0) throw ValidationException("Прибавка веса должна быть положительной");
        weight_kg += delta;
    }
};

}  // namespace sports_club
