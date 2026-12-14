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

struct Payment {
    int id{0};
    Member* member{nullptr};
    double amount{0.0};
    bool paid{false};
    bool refunded{false};

    void mark_paid() {
        if (member == nullptr) throw ValidationException("Для платежа должен быть указан участник клуба");
        if (amount <= 0.0) throw PaymentFailedException("Сумма платежа должна быть положительной");
        if (refunded) throw PaymentFailedException("Возвращённый платёж нельзя оплатить повторно");
        paid = true;
    }
    void refund() {
        if (!paid || refunded) throw PaymentFailedException("Платёж нельзя вернуть");
        refunded = true;
        paid = false;
    }
    bool is_successful() const { return paid && !refunded; }
};

}  // namespace sports_club
