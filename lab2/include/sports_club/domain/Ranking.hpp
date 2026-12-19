#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/Athlete.hpp"

#include <algorithm>
#include <utility>
#include <vector>

namespace sports_club {

struct Ranking {
    std::vector<std::pair<Athlete*, int>> points;

    void add_athlete(Athlete& athlete) {
        if (!athlete.active) throw ValidationException("Неактивного спортсмена нельзя включить в рейтинг");
        const auto found = std::find_if(points.begin(), points.end(), [&](const auto& item) {
            return item.first == &athlete;
        });
        if (found == points.end()) points.emplace_back(&athlete, 0);
    }

    void add_points(Athlete& athlete, int value) {
        if (value < 0) throw ValidationException("Некорректные рейтинговые очки");
        add_athlete(athlete);
        auto found = std::find_if(points.begin(), points.end(), [&](const auto& item) {
            return item.first == &athlete;
        });
        found->second += value;
        std::sort(points.begin(), points.end(), [](const auto& left, const auto& right) {
            if (left.second != right.second) return left.second > right.second;
            return left.first->name < right.first->name;
        });
    }

    int rank_of(const Athlete& athlete) const {
        for (std::size_t index = 0; index < points.size(); ++index) {
            if (points[index].first == &athlete) return static_cast<int>(index + 1);
        }
        return 0;
    }
};

}  // namespace sports_club
