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

struct Payroll {
    double gross_amount{0.0};
    double tax_percent{0.0};
    bool paid{false};
    Employee* employee{nullptr};

    double net_amount() const { if (gross_amount < 0.0 || tax_percent < 0.0 || tax_percent > 100.0) throw ValidationException("Некорректные начисления"); return gross_amount * (1.0 - tax_percent / 100.0); }
    void settle() { if (employee == nullptr) throw ValidationException("Начисление должно ссылаться на сотрудника"); if (paid || net_amount() <= 0.0) throw ValidationException("Зарплату нельзя выплатить"); paid = true; }
};

}  // namespace sports_club
