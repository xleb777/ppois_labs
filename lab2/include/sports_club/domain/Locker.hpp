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

struct Locker {
    int number{0};
    bool occupied{false};
    Member* member{nullptr};

    void assign(Member& new_member) {
        if (occupied || new_member.id <= 0 || !new_member.active) throw ResourceUnavailableException("Шкафчик нельзя назначить");
        member = &new_member;
        occupied = true;
    }
    void release() {
        if (!occupied) throw ValidationException("Шкафчик уже свободен");
        member = nullptr;
        occupied = false;
    }
};

}  // namespace sports_club
