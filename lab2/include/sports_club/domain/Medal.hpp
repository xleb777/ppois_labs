#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/Athlete.hpp"

#include <algorithm>
#include <cmath>
#include <deque>
#include <numeric>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace sports_club {

struct Medal {
    std::string type;
    int year{0};
    Athlete* athlete{nullptr};

    bool valid_year(int current_year) const { return year >= 1900 && year <= current_year; }
    std::string label() const {
        if (athlete == nullptr) throw ValidationException("У медали не указан спортсмен");
        return type + " medal, athlete " + std::to_string(athlete->id);
    }
};

}  // namespace sports_club
