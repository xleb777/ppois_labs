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

struct PromoCode {
    std::string code;
    double percent{0.0};
    int uses_left{0};

    bool available() const { return uses_left > 0 && percent >= 0.0 && percent <= 100.0; }
    double redeem(double price) {
        if (price < 0.0 || !available()) throw ValidationException("Промокод недоступен");
        --uses_left;
        return price * (1.0 - percent / 100.0);
    }
};

}  // namespace sports_club
