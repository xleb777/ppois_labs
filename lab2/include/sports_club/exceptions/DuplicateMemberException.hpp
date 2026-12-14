#pragma once

#include "sports_club/exceptions/ClubException.hpp"
#include "sports_club/exceptions/ValidationException.hpp"
#include "sports_club/exceptions/MemberNotFoundException.hpp"

#include <stdexcept>
#include <string>

namespace sports_club {
class DuplicateMemberException : public ClubException {
public:
    explicit DuplicateMemberException(const std::string& message) : ClubException(message) {}
};

}  // namespace sports_club
