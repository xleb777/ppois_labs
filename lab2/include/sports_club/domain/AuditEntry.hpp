#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/Employee.hpp"

#include <string>

namespace sports_club {

struct AuditEntry {
    std::string action;
    int day{0};
    Employee* responsible{nullptr};

    std::string describe() const {
        if (responsible == nullptr) throw ValidationException("Для записи аудита нужен ответственный сотрудник");
        return responsible->name + ": " + action;
    }

    bool newer_than(int other_day) const { return day > other_day; }
};

}  // namespace sports_club
