#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/Sport.hpp"

#include <string>

namespace sports_club {

struct GymHall {
    std::string name;
    Sport* sport{nullptr};
    int capacity{0};
    bool reserved{false};

    bool supports(const Sport& candidate) const { return sport == &candidate; }

    void reserve() {
        if (sport == nullptr || reserved || capacity <= 0) {
            throw ResourceUnavailableException("Зал недоступен для бронирования или не связан с видом спорта");
        }
        reserved = true;
    }

    void release() {
        if (!reserved) throw ValidationException("Зал не был забронирован");
        reserved = false;
    }
};

}  // namespace sports_club
