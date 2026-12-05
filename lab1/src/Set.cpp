#include "Set.h"

#include <string>

#include "Set.tpp"

template class Set<int>;
template class Set<Set<int>>;
template class Set<Set<Set<int>>>;

template class Set<std::string>;
template class Set<Set<std::string>>;
template class Set<Set<Set<std::string>>>;