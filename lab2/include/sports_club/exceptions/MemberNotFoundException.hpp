#pragma once

#include "sports_club/exceptions/ClubException.hpp"
#include "sports_club/exceptions/ValidationException.hpp"

#include <stdexcept>
#include <string>

namespace sports_club {
class MemberNotFoundException : public ClubException {
public:
    explicit MemberNotFoundException(const std::string& message) : ClubException(message) {}
};

}  // namespace sports_club
