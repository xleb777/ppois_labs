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

struct Equipment {
    std::string name;
    int total_units{0};
    int available_units{0};

    void borrow() {
        if (available_units <= 0) throw EquipmentUnavailableException("Нет свободного инвентаря");
        --available_units;
    }
    void give_back() {
        if (available_units >= total_units) throw ValidationException("Возвращено больше инвентаря, чем числится");
        ++available_units;
    }
};

}  // namespace sports_club
