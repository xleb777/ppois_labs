#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/Member.hpp"
#include "sports_club/domain/TrainingSession.hpp"

#include <algorithm>
#include <cmath>
#include <deque>
#include <numeric>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace sports_club {

struct Waitlist {
    TrainingSession* session{nullptr};
    std::vector<Member*> waiting_members;

    void join(Member& member) {
        if (session == nullptr || member.id <= 0 || !member.active) throw ValidationException("Лист ожидания должен быть связан с тренировкой и активным участником");
        if (std::find(waiting_members.begin(), waiting_members.end(), &member) != waiting_members.end()) throw ValidationException("Нельзя добавить участника в лист ожидания повторно");
        waiting_members.push_back(&member);
    }
    Member& next_member() {
        if (waiting_members.empty()) throw BookingNotFoundException("Лист ожидания пуст");
        Member& result = *waiting_members.front(); waiting_members.erase(waiting_members.begin()); return result;
    }
};

}  // namespace sports_club
