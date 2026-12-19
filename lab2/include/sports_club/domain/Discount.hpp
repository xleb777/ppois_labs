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

struct Discount {
    std::string code;
    double percent{0.0};
    int expires_day{0};

    bool valid_on(int day) const { return percent >= 0.0 && percent <= 100.0 && day <= expires_day; }
    double apply(double price, int day) const {
        if (price < 0.0) throw ValidationException("Цена не может быть отрицательной");
        if (!valid_on(day)) throw ValidationException("Скидка недействительна");
        return price * (1.0 - percent / 100.0);
    }
};

}  // namespace sports_club
