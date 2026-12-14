#pragma once

#include "sports_club/exceptions/ClubException.hpp"
#include "sports_club/exceptions/ValidationException.hpp"
#include "sports_club/exceptions/MemberNotFoundException.hpp"
#include "sports_club/exceptions/DuplicateMemberException.hpp"
#include "sports_club/exceptions/MembershipExpiredException.hpp"
#include "sports_club/exceptions/InsufficientBalanceException.hpp"
#include "sports_club/exceptions/ScheduleConflictException.hpp"

#include <stdexcept>
#include <string>

namespace sports_club {
class ClassFullException : public ClubException {
public:
    explicit ClassFullException(const std::string& message) : ClubException(message) {}
};

}  // namespace sports_club
