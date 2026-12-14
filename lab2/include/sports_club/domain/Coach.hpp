#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/Athlete.hpp"
#include "sports_club/domain/Sport.hpp"

#include <algorithm>
#include <string>
#include <vector>

namespace sports_club {

struct Coach {
    int id{0};
    std::string name;
    Sport* specialization{nullptr};
    int athlete_limit{0};
    std::vector<Athlete*> assigned_athletes;

    bool specializes_in(const Sport& sport) const { return specialization == &sport; }

    void assign_athlete(Athlete& athlete) {
        if (specialization == nullptr || !athlete.active) {
            throw ValidationException("Тренер должен иметь специализацию, а спортсмен должен быть активен");
        }
        if (static_cast<int>(assigned_athletes.size()) >= athlete_limit) {
            throw ResourceUnavailableException("У тренера нет свободных мест");
        }
        if (std::find(assigned_athletes.begin(), assigned_athletes.end(), &athlete) != assigned_athletes.end()) {
            throw ValidationException("Спортсмен уже назначен тренеру");
        }
        assigned_athletes.push_back(&athlete);
    }

    void release_athlete(Athlete& athlete) {
        const auto found = std::find(assigned_athletes.begin(), assigned_athletes.end(), &athlete);
        if (found == assigned_athletes.end()) throw ValidationException("У тренера нет такого спортсмена");
        assigned_athletes.erase(found);
    }
};

}  // namespace sports_club
