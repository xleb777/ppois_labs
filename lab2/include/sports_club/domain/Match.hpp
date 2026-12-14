#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/Score.hpp"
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

struct Match {
    Team* home_team{nullptr};
    Team* away_team{nullptr};
    Score score;
    bool finished{false};

    void record_result(const Score& final_score) {
        if (finished || home_team == nullptr || away_team == nullptr || home_team == away_team)
            throw ValidationException("Матч нельзя завершить");
        score = final_score;
        finished = true;
    }
    std::string winner() const {
        if (!finished || home_team == nullptr || away_team == nullptr) throw ValidationException("Результат матча ещё не зафиксирован");
        return score.outcome() == "draw" ? "draw" : (score.outcome() == "home" ? home_team->name : away_team->name);
    }
};

}  // namespace sports_club
