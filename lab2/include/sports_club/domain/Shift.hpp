#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/Employee.hpp"

#include <algorithm>
#include <cmath>
#include <deque>
#include <numeric>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace sports_club {

struct Shift {
    int start_minute{0};
    int end_minute{0};
    bool closed{false};
    Employee* employee{nullptr};

    int duration() const { return closed && end_minute >= start_minute ? end_minute - start_minute : 0; }
    void close(int finish_minute) {
        if (employee == nullptr) throw ValidationException("Смена должна ссылаться на сотрудника");
        if (closed || finish_minute < start_minute) throw ValidationException("Смену нельзя закрыть");
        end_minute = finish_minute; closed = true;
    }
};

}  // namespace sports_club
