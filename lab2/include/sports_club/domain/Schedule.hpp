#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/TimeSlot.hpp"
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

struct Schedule {
    std::deque<TrainingSession> sessions;
    int day{0};
    int max_sessions{20};

    void add_session(const TrainingSession& session) {
        if (static_cast<int>(sessions.size()) >= max_sessions) throw ResourceUnavailableException("Расписание заполнено");
        if (std::any_of(sessions.begin(), sessions.end(), [&](const auto& item) { return item.id == session.id; }))
            throw ValidationException("Тренировка с таким идентификатором уже существует");
        sessions.push_back(session);
    }
    TrainingSession& find_session(int session_id) {
        const auto found = std::find_if(sessions.begin(), sessions.end(), [&](const auto& item) { return item.id == session_id; });
        if (found == sessions.end()) throw BookingNotFoundException("Тренировка не найдена");
        return *found;
    }
    const TrainingSession& find_session(int session_id) const {
        const auto found = std::find_if(sessions.begin(), sessions.end(), [&](const auto& item) { return item.id == session_id; });
        if (found == sessions.end()) throw BookingNotFoundException("Тренировка не найдена");
        return *found;
    }
    bool has_conflict(const TimeSlot& slot) const {
        return std::any_of(sessions.begin(), sessions.end(), [&](const auto& item) {
            TimeSlot session_slot{item.start_minute, item.start_minute + item.duration_minutes, day};
            return slot.overlaps(session_slot);
        });
    }
};

}  // namespace sports_club
