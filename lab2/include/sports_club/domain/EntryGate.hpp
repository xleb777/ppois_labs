#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/AccessCard.hpp"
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

struct EntryGate {
    std::string name;
    bool open{true};
    int successful_passes{0};
    std::vector<AccessCard*> authorized_cards;

    void open_gate() { open = true; }
    bool admit(const AccessCard& card, const Member& member) {
        const bool registered = std::find(authorized_cards.begin(), authorized_cards.end(), &card) != authorized_cards.end();
        if (!open || !registered || !card.authorizes(member)) return false;
        ++successful_passes; return true;
    }
};

}  // namespace sports_club
