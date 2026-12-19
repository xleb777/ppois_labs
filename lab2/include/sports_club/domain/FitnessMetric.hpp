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

struct FitnessMetric {
    std::string name;
    double value{0.0};
    std::string unit;

    void increase(double delta) { if (delta < 0.0) throw ValidationException("Изменение показателя не может быть отрицательным"); value += delta; }
    bool reached(double threshold) const { return value >= threshold; }
};

}  // namespace sports_club
