#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/Member.hpp"
#include "sports_club/domain/MembershipPlan.hpp"

#include <algorithm>
#include <cmath>
#include <deque>
#include <numeric>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace sports_club {

struct Membership {
    int id{0};
    Member* member{nullptr};
    MembershipPlan plan;
    int start_day{0};
    int end_day{0};
    int visits_left{0};
    bool frozen{false};

    bool active_on(int day) const { return member != nullptr && member->active && !frozen && day >= start_day && day <= end_day && visits_left != 0; }
    void consume_visit(int day) {
        if (!active_on(day)) throw MembershipExpiredException("Абонемент не действует или закончились посещения");
        if (visits_left > 0) --visits_left;
    }
    void renew(const MembershipPlan& next_plan, int today) {
        if (next_plan.duration_days <= 0) throw ValidationException("Длительность тарифа должна быть положительной");
        plan = next_plan;
        start_day = today;
        end_day = today + next_plan.duration_days - 1;
        visits_left = next_plan.visit_limit == 0 ? -1 : next_plan.visit_limit;
        frozen = false;
    }
    void freeze() { frozen = true; }
};

}  // namespace sports_club
