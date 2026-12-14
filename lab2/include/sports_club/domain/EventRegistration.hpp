#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/Competition.hpp"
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

struct EventRegistration {
    bool paid{false};
    bool cancelled{false};
    Member* participant{nullptr};
    Competition* event{nullptr};

    void pay() {
        if (participant == nullptr || event == nullptr) throw ValidationException("Регистрация должна ссылаться на участника и соревнование");
        if (cancelled) throw ValidationException("Отменённую регистрацию нельзя оплатить");
        paid = true;
    }
    void cancel() { if (cancelled) throw ValidationException("Регистрация уже отменена"); cancelled = true; paid = false; }
};

}  // namespace sports_club
