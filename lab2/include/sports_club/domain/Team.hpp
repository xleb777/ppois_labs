#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/Athlete.hpp"
#include "sports_club/domain/Sport.hpp"

#include <algorithm>
#include <string>
#include <vector>

namespace sports_club {

struct Team {
    std::string name;
    Sport* sport{nullptr};
    int max_players{0};
    std::vector<Athlete*> athletes;

    void add_athlete(Athlete& athlete) {
        if (sport == nullptr || athlete.id <= 0 || !athlete.active || max_players <= 0 ||
            static_cast<int>(athletes.size()) >= max_players ||
            !sport->accepts_team_size(static_cast<int>(athletes.size()) + 1)) {
            throw ValidationException("Нельзя добавить спортсмена в команду");
        }
        if (std::find(athletes.begin(), athletes.end(), &athlete) != athletes.end()) {
            throw ValidationException("Спортсмен уже в команде");
        }
        athletes.push_back(&athlete);
    }

    void remove_athlete(Athlete& athlete) {
        const auto found = std::find(athletes.begin(), athletes.end(), &athlete);
        if (found == athletes.end()) {
            throw MemberNotFoundException("Спортсмен не найден в команде");
        }
        athletes.erase(found);
    }
};

}  // namespace sports_club
