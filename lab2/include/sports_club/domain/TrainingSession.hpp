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

struct TrainingSession {
    int id{0};
    std::string title;
    int start_minute{0};
    int duration_minutes{60};
    int capacity{0};
    std::vector<Member*> participants;

    bool is_full() const { return capacity > 0 && static_cast<int>(participants.size()) >= capacity; }
    int remaining_places() const { return capacity <= 0 ? 0 : std::max(0, capacity - static_cast<int>(participants.size())); }
    void enroll(Member& member) {
        if (member.id <= 0 || !member.active) throw ValidationException("Некорректный или неактивный участник");
        if (std::find(participants.begin(), participants.end(), &member) != participants.end()) throw ValidationException("Участник уже записан");
        if (is_full()) throw ClassFullException("На тренировке нет свободных мест");
        participants.push_back(&member);
    }
    void remove(Member& member) {
        const auto found = std::find(participants.begin(), participants.end(), &member);
        if (found == participants.end()) throw BookingNotFoundException("Запись участника не найдена");
        participants.erase(found);
    }
};

}  // namespace sports_club
