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

struct Complaint {
    int id{0};
    Member* reporter{nullptr};
    std::string description;
    bool resolved{false};

    void resolve() { resolved = true; }
    bool needs_attention() const { return !resolved && reporter != nullptr && !description.empty(); }
};

}  // namespace sports_club
