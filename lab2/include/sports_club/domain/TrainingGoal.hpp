#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/FitnessMetric.hpp"

#include <algorithm>

namespace sports_club {

struct TrainingGoal {
    FitnessMetric* metric{nullptr};
    double target{0.0};
    double current{0.0};

    void update(double value) {
        if (metric == nullptr) throw ValidationException("Цель должна быть связана с метрикой физической подготовки");
        if (value < current) throw ValidationException("Целевой прогресс не может уменьшаться");
        current = value;
        metric->value = value;
    }

    double progress_percent() const {
        return target <= 0.0 ? 0.0 : std::min(100.0, current * 100.0 / target);
    }
};

}  // namespace sports_club
