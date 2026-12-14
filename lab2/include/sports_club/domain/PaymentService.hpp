#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/Member.hpp"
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

struct PaymentService {
    std::deque<Payment> payments;
    int sequence{1};

    Payment& collect(Member& member, double amount) {
        if (member.id <= 0 || !member.active || amount <= 0.0) throw PaymentFailedException("Невозможно создать платёж");
        Payment payment;
        payment.id = sequence++;
        payment.member = &member;
        payment.amount = amount;
        payment.mark_paid();
        payments.push_back(payment);
        return payments.back();
    }
    double revenue() const {
        double result = 0.0;
        for (const auto& payment : payments) if (payment.is_successful()) result += payment.amount;
        return result;
    }
};

}  // namespace sports_club
