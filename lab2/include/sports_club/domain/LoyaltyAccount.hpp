#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/Member.hpp"

#include <algorithm>
#include <cmath>
#include <deque>
#include <numeric>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace sports_club {

struct LoyaltyAccount {
    Member* owner{nullptr};
    int points{0};
    int lifetime_earned{0};

    void earn(int amount) {
        if (owner == nullptr) throw ValidationException("Бонусный счёт должен быть связан с участником");
        if (amount <= 0) throw ValidationException("Баллы должны быть положительными");
        points += amount; lifetime_earned += amount; owner->add_points(amount);
    }
    void redeem(int amount) {
        if (owner == nullptr) throw ValidationException("Бонусный счёт должен быть связан с участником");
        if (amount <= 0 || amount > points) throw InsufficientBalanceException("Недостаточно бонусных баллов");
        points -= amount;
    }
};

}  // namespace sports_club
