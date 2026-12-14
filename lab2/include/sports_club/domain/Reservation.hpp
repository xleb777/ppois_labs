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

struct Reservation {
    int id{0};
    Member* member{nullptr};
    TrainingSession* session{nullptr};
    std::string state{"pending"};

    void confirm() {
        if (member == nullptr || session == nullptr) throw ValidationException("Для записи должны быть заданы участник и тренировка");
        if (state != "pending") throw ValidationException("Подтвердить можно только ожидающую запись");
        state = "confirmed";
    }
    void cancel() {
        if (state == "cancelled") throw ValidationException("Запись уже отменена");
        state = "cancelled";
    }
};

}  // namespace sports_club
