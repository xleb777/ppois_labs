#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/Coach.hpp"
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

struct GroupClass {
    std::string title;
    Coach* coach{nullptr};
    int capacity{0};
    std::vector<Member*> participants;

    void enroll(Member& member) {
        if (member.id <= 0 || !member.active) throw ValidationException("Некорректный участник");
        if (static_cast<int>(participants.size()) >= capacity) throw ClassFullException("Групповое занятие заполнено");
        if (std::find(participants.begin(), participants.end(), &member) != participants.end()) throw ValidationException("Участник уже в группе");
        participants.push_back(&member);
    }
    void leave(Member& member) {
        const auto found = std::find(participants.begin(), participants.end(), &member);
        if (found == participants.end()) throw BookingNotFoundException("Участник не найден в группе");
        participants.erase(found);
    }
};

}  // namespace sports_club
