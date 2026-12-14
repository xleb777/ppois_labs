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

struct Invoice {
    std::string number;
    double subtotal{0.0};
    double tax_rate{0.0};
    bool settled{false};

    double total() const {
        if (subtotal < 0.0 || tax_rate < 0.0) throw ValidationException("Сумма и налог не могут быть отрицательными");
        return subtotal * (1.0 + tax_rate / 100.0);
    }
    void settle() {
        if (total() <= 0.0) throw ValidationException("Нельзя закрыть пустой счёт");
        settled = true;
    }
};

}  // namespace sports_club
