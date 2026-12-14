#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/Member.hpp"
#include "sports_club/domain/Membership.hpp"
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

struct MembershipService {
    std::deque<Membership> memberships;
    int sequence{1};

    Membership& create(Member& member, const MembershipPlan& plan, int start_day) {
        if (member.id <= 0 || !member.active || plan.duration_days <= 0) throw ValidationException("Нельзя создать абонемент с такими данными");
        Membership result;
        result.id = sequence++;
        result.member = &member;
        result.renew(plan, start_day);
        memberships.push_back(result);
        return memberships.back();
    }
    Membership* find_active(Member& member, int day) {
        auto found = std::find_if(memberships.begin(), memberships.end(), [&](const auto& item) { return item.member == &member && item.active_on(day); });
        return found == memberships.end() ? nullptr : &*found;
    }
};

}  // namespace sports_club
