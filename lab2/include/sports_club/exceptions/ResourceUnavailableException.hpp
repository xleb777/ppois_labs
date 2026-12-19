#pragma once

#include "sports_club/exceptions/ClubException.hpp"
#include "sports_club/exceptions/ValidationException.hpp"
#include "sports_club/exceptions/MemberNotFoundException.hpp"
#include "sports_club/exceptions/DuplicateMemberException.hpp"
#include "sports_club/exceptions/MembershipExpiredException.hpp"
#include "sports_club/exceptions/InsufficientBalanceException.hpp"
#include "sports_club/exceptions/ScheduleConflictException.hpp"
#include "sports_club/exceptions/ClassFullException.hpp"

#include <stdexcept>
#include <string>

namespace sports_club {
class ResourceUnavailableException : public ClubException {
public:
    explicit ResourceUnavailableException(const std::string& message) : ClubException(message) {}
};

}  // namespace sports_club
