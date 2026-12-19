#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/GymHall.hpp"

#include <algorithm>
#include <cmath>
#include <deque>
#include <numeric>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace sports_club {

struct Branch {
    std::string name;
    std::string address;
    std::vector<GymHall> halls;

    void add_hall(const GymHall& hall) {
        if (hall.name.empty()) throw ValidationException("У зала должно быть название");
        if (std::any_of(halls.begin(), halls.end(), [&](const auto& item) { return item.name == hall.name; })) throw ValidationException("Зал уже существует");
        halls.push_back(hall);
    }
    bool has_hall(const std::string& hall_name) const { return std::any_of(halls.begin(), halls.end(), [&](const auto& hall) { return hall.name == hall_name; }); }
};

}  // namespace sports_club
