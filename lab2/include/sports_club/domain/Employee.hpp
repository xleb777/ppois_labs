#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/Branch.hpp"

#include <algorithm>
#include <cmath>
#include <deque>
#include <numeric>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace sports_club {

struct Employee {
    std::string name;
    std::string role;
    double hourly_rate{0.0};
    double hours_worked{0.0};
    Branch* branch{nullptr};

    void log_hours(double hours) { if (hours <= 0.0) throw ValidationException("Количество часов должно быть положительным"); hours_worked += hours; }
    double salary() const { return hourly_rate * hours_worked; }
};

}  // namespace sports_club
