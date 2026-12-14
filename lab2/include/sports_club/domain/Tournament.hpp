#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/Team.hpp"

#include <algorithm>
#include <cmath>
#include <deque>
#include <numeric>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace sports_club {

struct Tournament {
    std::string title;
    int rounds{0};
    bool finished{false};
    std::vector<Team*> teams;

    void add_team(Team& team) {
        if (finished || team.name.empty()) throw ValidationException("Нельзя добавить команду в турнир");
        if (std::any_of(teams.begin(), teams.end(), [&](const auto* item) { return item == &team || item->name == team.name; }))
            throw ValidationException("Команда уже участвует");
        teams.push_back(&team);
    }
    void finish() {
        if (teams.size() < 2) throw ValidationException("Для завершения турнира нужны минимум две команды");
        finished = true;
    }
};

}  // namespace sports_club
