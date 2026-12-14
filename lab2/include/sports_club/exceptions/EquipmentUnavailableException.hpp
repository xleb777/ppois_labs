#pragma once

#include "sports_club/exceptions/ClubException.hpp"
#include "sports_club/exceptions/ValidationException.hpp"
#include "sports_club/exceptions/MemberNotFoundException.hpp"
#include "sports_club/exceptions/DuplicateMemberException.hpp"
#include "sports_club/exceptions/MembershipExpiredException.hpp"
#include "sports_club/exceptions/InsufficientBalanceException.hpp"
#include "sports_club/exceptions/ScheduleConflictException.hpp"
#include "sports_club/exceptions/ClassFullException.hpp"
#include "sports_club/exceptions/ResourceUnavailableException.hpp"
#include "sports_club/exceptions/PaymentFailedException.hpp"
#include "sports_club/exceptions/BookingNotFoundException.hpp"
#include "sports_club/exceptions/InvalidCredentialsException.hpp"

#include <stdexcept>
#include <string>

namespace sports_club {
class EquipmentUnavailableException : public ClubException {
public:
    explicit EquipmentUnavailableException(const std::string& message) : ClubException(message) {}
};

}  // namespace sports_club
