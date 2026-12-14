#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/Supplier.hpp"

#include <algorithm>
#include <cmath>
#include <deque>
#include <numeric>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace sports_club {

struct PurchaseOrder {
    int id{0};
    double amount{0.0};
    bool approved{false};
    bool received{false};
    Supplier* supplier{nullptr};

    void approve() {
        if (supplier == nullptr) throw ValidationException("У заказа должен быть поставщик");
        if (amount <= 0.0 || approved) throw ValidationException("Заказ нельзя согласовать");
        approved = true;
    }
    void mark_received() {
        if (!approved || received) throw ValidationException("Получить можно только согласованный заказ");
        received = true;
    }
};

}  // namespace sports_club
