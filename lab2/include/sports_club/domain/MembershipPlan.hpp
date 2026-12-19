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

struct MembershipPlan {
    std::string name;
    double monthly_price{0.0};
    int duration_days{30};
    int visit_limit{0};

    double price_for_months(int months) const {
        if (months <= 0 || monthly_price < 0.0) throw ValidationException("Некорректный период или цена тарифа");
        return monthly_price * months;
    }
    bool permits_visits(int visits) const { return visits >= 0 && (visit_limit == 0 || visits <= visit_limit); }
};

}  // namespace sports_club
