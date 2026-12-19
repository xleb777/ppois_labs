#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/Member.hpp"

#include <algorithm>
#include <cmath>
#include <deque>
#include <numeric>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace sports_club {

struct Competition {
    std::string name;
    int capacity{0};
    bool registration_open{true};
    std::vector<Member*> participants;

    void register_participant(Member& member) {
        if (!registration_open || !member.active || static_cast<int>(participants.size()) >= capacity)
            throw ResourceUnavailableException("Регистрация на соревнование недоступна");
        if (std::find(participants.begin(), participants.end(), &member) != participants.end())
            throw ValidationException("Участник уже зарегистрирован");
        participants.push_back(&member);
    }
    void close_registration() { registration_open = false; }
};

}  // namespace sports_club
