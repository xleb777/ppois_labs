#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/Equipment.hpp"
#include "sports_club/domain/Member.hpp"

#include <string>

namespace sports_club {

struct MaintenanceRecord {
    Equipment* equipment{nullptr};
    std::string description;
    int opened_day{0};
    bool resolved{false};
    Member* author{nullptr};

    void resolve() { resolved = true; }
    bool overdue(int today, int allowed_days) const {
        return equipment != nullptr && !resolved && today - opened_day > allowed_days;
    }
};

}  // namespace sports_club
