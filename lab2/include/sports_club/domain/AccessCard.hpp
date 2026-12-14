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

struct AccessCard {
    std::string number;
    bool active{true};
    Member* owner{nullptr};

    void enable() { active = true; }
    void disable() { active = false; }
    bool authorizes(const Member& member) const { return active && owner == &member && member.active; }
};

}  // namespace sports_club
