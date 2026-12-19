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

struct Feedback {
    int rating{0};
    std::string comment;
    Member* author{nullptr};

    bool positive() const { return rating >= 4 && rating <= 5; }
    void revise(int new_rating, const std::string& new_comment) {
        if (author == nullptr) throw ValidationException("Отзыв должен быть связан с участником");
        if (new_rating < 1 || new_rating > 5 || new_comment.empty()) throw ValidationException("Некорректный отзыв");
        rating = new_rating; comment = new_comment;
    }
};

}  // namespace sports_club
