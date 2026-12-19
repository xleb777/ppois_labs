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

struct ClubStatistics {
    int active_members{0};
    int total_members{0};
    int visits{0};
    std::vector<Member*> member_records;

    double active_member_percent() const { return total_members <= 0 ? 0.0 : 100.0 * active_members / total_members; }
    double visits_per_member() const { return total_members <= 0 ? 0.0 : static_cast<double>(visits) / total_members; }
};

}  // namespace sports_club
