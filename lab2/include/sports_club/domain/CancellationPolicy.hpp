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

struct CancellationPolicy {
    int free_cancellation_minutes{0};
    double fee_percent{0.0};

    bool may_cancel(int minutes_before) const { return minutes_before >= free_cancellation_minutes; }
    double fee(double price, int minutes_before) const {
        if (price < 0.0 || fee_percent < 0.0 || fee_percent > 100.0) throw ValidationException("Некорректные параметры отмены");
        return may_cancel(minutes_before) ? 0.0 : price * fee_percent / 100.0;
    }
};

}  // namespace sports_club
