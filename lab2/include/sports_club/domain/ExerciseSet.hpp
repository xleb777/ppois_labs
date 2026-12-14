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

struct ExerciseSet {
    int repetitions{0};
    double weight_kg{0.0};
    bool completed{false};
    Exercise* exercise{nullptr};

    double volume_kg() const { return repetitions * weight_kg; }
    void complete() {
        if (exercise == nullptr) throw ValidationException("Подход должен быть связан с объектом упражнения");
        if (repetitions <= 0 || weight_kg < 0.0) throw ValidationException("Подход содержит некорректные параметры");
        completed = true;
    }
};

}  // namespace sports_club
