#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/Discount.hpp"

#include <algorithm>
#include <cmath>
#include <deque>
#include <numeric>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace sports_club {

struct Coupon {
    std::string code;
    double discount_percent{0.0};
    int remaining_uses{0};
    Discount discount;

    double apply(double amount) const {
        if (amount < 0.0 || discount_percent < 0.0 || discount_percent > 100.0 || remaining_uses <= 0) throw ValidationException("Купон недействителен");
        return amount * (1.0 - discount_percent / 100.0);
    }
    void consume() { if (remaining_uses <= 0) throw ValidationException("Лимит использований купона исчерпан"); --remaining_uses; }
};

}  // namespace sports_club
