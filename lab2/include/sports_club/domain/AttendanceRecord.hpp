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

struct AttendanceRecord {
    Member* participant{nullptr};
    TrainingSession* session{nullptr};
    int check_in_minute{0};
    int check_out_minute{-1};

    void finish(int minute) {
        if (participant == nullptr || session == nullptr) throw ValidationException("Для посещения должны быть указаны участник и тренировка");
        if (minute < check_in_minute || check_out_minute >= 0) throw ValidationException("Некорректное закрытие посещения");
        check_out_minute = minute;
    }
    int duration() const { return check_out_minute < 0 ? 0 : check_out_minute - check_in_minute; }
};

}  // namespace sports_club
