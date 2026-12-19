#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/Payment.hpp"

#include <algorithm>
#include <cmath>
#include <deque>
#include <numeric>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace sports_club {

struct RevenueReport {
    int period_days{30};
    std::string currency{"RUB"};
    std::vector<Payment*> transactions;

    double total() const {
        double result = 0.0;
        for (const auto* payment : transactions) if (payment != nullptr && payment->is_successful()) result += payment->amount;
        return result;
    }
    double average_payment() const {
        std::size_t successful = 0;
        for (const auto* payment : transactions) if (payment != nullptr && payment->is_successful()) ++successful;
        return successful == 0 ? 0.0 : total() / static_cast<double>(successful);
    }
};

}  // namespace sports_club
