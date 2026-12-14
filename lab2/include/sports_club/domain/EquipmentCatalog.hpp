#pragma once

#include "sports_club/exceptions.hpp"
#include "sports_club/domain/Equipment.hpp"

#include <algorithm>
#include <cmath>
#include <deque>
#include <numeric>
#include <optional>
#include <string>
#include <utility>
#include <vector>

namespace sports_club {

struct EquipmentCatalog {
    std::vector<Equipment*> items;
    int storage_limit{100};

    void add(Equipment& equipment) {
        if (static_cast<int>(items.size()) >= storage_limit) throw ResourceUnavailableException("Каталог инвентаря заполнен");
        if (equipment.name.empty() || std::any_of(items.begin(), items.end(), [&](const auto* item) { return item == &equipment || item->name == equipment.name; }))
            throw ValidationException("Инвентарь имеет пустое или повторяющееся название");
        items.push_back(&equipment);
    }
    int available_units() const { int total = 0; for (const auto* item : items) if (item != nullptr) total += item->available_units; return total; }
};

}  // namespace sports_club
