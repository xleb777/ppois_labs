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

struct Supplier {
    std::string name;
    double rating{0.0};
    int deliveries{0};

    void rate(double value) {
        if (value < 1.0 || value > 5.0) throw ValidationException("Рейтинг должен быть от 1 до 5");
        rating = deliveries == 0 ? value : (rating * deliveries + value) / (deliveries + 1);
        ++deliveries;
    }
    bool reliable() const { return deliveries > 0 && rating >= 4.0; }
};

}  // namespace sports_club
