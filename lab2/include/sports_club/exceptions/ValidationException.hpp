#pragma once

#include "sports_club/exceptions/ClubException.hpp"

#include <stdexcept>
#include <string>

namespace sports_club {
class ValidationException : public ClubException {
public:
    explicit ValidationException(const std::string& message) : ClubException(message) {}
};

}  // namespace sports_club
