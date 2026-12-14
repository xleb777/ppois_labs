#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/Exercise.hpp"

#include <algorithm>
#include <cmath>
#include <deque>
#include <numeric>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace sports_club {

struct WorkoutPlan {
    std::string name;
    int weekly_sessions{0};
    std::vector<Exercise*> exercises;

    void add_exercise(Exercise& exercise) {
        if (exercise.name.empty()) throw ValidationException("Название упражнения пустое");
        if (std::find(exercises.begin(), exercises.end(), &exercise) == exercises.end()) exercises.push_back(&exercise);
    }
    int estimated_workload() const { return weekly_sessions * static_cast<int>(exercises.size()); }
};

}  // namespace sports_club
