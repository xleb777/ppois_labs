#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/Locker.hpp"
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

struct LockerAssignment {
    Locker* locker{nullptr};
    Member* member{nullptr};
    bool active{true};

    bool belongs_to(const Member& candidate) const { return active && member == &candidate && locker != nullptr && locker->member == &candidate; }
    void terminate() { active = false; }
};

}  // namespace sports_club
