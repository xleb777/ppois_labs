#pragma once

#include "sports_club/exceptions/ClubException.hpp"
#include "sports_club/exceptions/ValidationException.hpp"
#include "sports_club/exceptions/MemberNotFoundException.hpp"
#include "sports_club/exceptions/DuplicateMemberException.hpp"
#include "sports_club/exceptions/MembershipExpiredException.hpp"

#include <stdexcept>
#include <string>

namespace sports_club {
class InsufficientBalanceException : public ClubException {
public:
    explicit InsufficientBalanceException(const std::string& message) : ClubException(message) {}
};

}  // namespace sports_club
