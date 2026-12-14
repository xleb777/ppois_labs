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

struct Notification {
    std::string message;
    bool read{false};
    Member* recipient{nullptr};

    void mark_read() { read = true; }
    bool unseen() const { return !read && recipient != nullptr; }
};

}  // namespace sports_club
