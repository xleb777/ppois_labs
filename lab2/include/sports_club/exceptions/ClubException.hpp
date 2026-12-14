#pragma once


#include <stdexcept>
#include <string>

namespace sports_club {
class ClubException : public std::runtime_error {
public:
    explicit ClubException(const std::string& message) : std::runtime_error(message) {}
};

}  // namespace sports_club
