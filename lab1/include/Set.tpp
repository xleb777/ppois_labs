#ifndef LAB1_SET_TPP
#define LAB1_SET_TPP

template <typename T>
Set<T>::Set(std::initializer_list<T> values) {
    for (const auto& value : values) {
        add(value);
    }
}

template <typename T>
bool Set<T>::contains(const T& value) const {
    return std::find(elements_.begin(), elements_.end(), value) != elements_.end();
}

template <typename T>
bool Set<T>::contains(const Set& value) const {
    return std::find(nested_.begin(), nested_.end(), value) != nested_.end();
}

template <typename T>
bool Set<T>::operator[](const T& value) const {
    return contains(value);
}

template <typename T>
bool Set<T>::operator[](const Set& value) const {
    return contains(value);
}

template <typename T>
void Set<T>::add(const T& value) {
    if (!contains(value)) {
        elements_.push_back(value);
    }
}

template <typename T>
void Set<T>::add(T&& value) {
    if (!contains(value)) {
        elements_.push_back(std::move(value));
    }
}

template <typename T>
void Set<T>::add(const Set& value) {
    if (!contains(value)) {
        nested_.push_back(value);
    }
}

template <typename T>
bool Set<T>::remove(const T& value) {
    const auto found = std::find(elements_.begin(), elements_.end(), value);
    if (found == elements_.end()) {
        return false;
    }
    elements_.erase(found);
    return true;
}

template <typename T>
bool Set<T>::remove(const Set& value) {
    const auto found = std::find(nested_.begin(), nested_.end(), value);
    if (found == nested_.end()) {
        return false;
    }
    nested_.erase(found);
    return true;
}

template <typename T>
void Set<T>::clear() noexcept {
    elements_.clear();
    nested_.clear();
}

template <typename T>
bool Set<T>::isEmpty() const noexcept {
    return elements_.empty() && nested_.empty();
}

template <typename T>
typename Set<T>::size_type Set<T>::cardinality() const noexcept {
    return size();
}

template <typename T>
typename Set<T>::size_type Set<T>::size() const noexcept {
    return elements_.size() + nested_.size();
}

template <typename T>
typename Set<T>::size_type Set<T>::nestedSize() const noexcept {
    return nested_.size();
}

template <typename T>
typename Set<T>::const_iterator Set<T>::begin() const noexcept {
    return elements_.cbegin();
}

template <typename T>
typename Set<T>::const_iterator Set<T>::end() const noexcept {
    return elements_.cend();
}

template <typename T>
typename Set<T>::nested_const_iterator Set<T>::nestedBegin() const noexcept {
    return nested_.cbegin();
}

template <typename T>
typename Set<T>::nested_const_iterator Set<T>::nestedEnd() const noexcept {
    return nested_.cend();
}

template <typename T>
Set<T> Set<T>::operator+(const Set& other) const {
    Set result(*this);
    result += other;
    return result;
}

template <typename T>
Set<T>& Set<T>::operator+=(const Set& other) {
    if (this == &other) {
        return *this;
    }
    for (const auto& item : other.elements_) {
        add(item);
    }
    for (const auto& item : other.nested_) {
        add(item);
    }
    return *this;
}

template <typename T>
Set<T> Set<T>::operator*(const Set& other) const {
    Set result;
    for (const auto& item : elements_) {
        if (other.contains(item)) {
            result.add(item);
        }
    }
    for (const auto& item : nested_) {
        if (other.contains(item)) {
            result.add(item);
        }
    }
    return result;
}

template <typename T>
Set<T>& Set<T>::operator*=(const Set& other) {
    if (this != &other) {
        *this = *this * other;
    }
    return *this;
}

template <typename T>
Set<T> Set<T>::operator-(const Set& other) const {
    Set result;
    for (const auto& item : elements_) {
        if (!other.contains(item)) {
            result.add(item);
        }
    }
    for (const auto& item : nested_) {
        if (!other.contains(item)) {
            result.add(item);
        }
    }
    return result;
}

template <typename T>
Set<T>& Set<T>::operator-=(const Set& other) {
    if (this == &other) {
        clear();
    } else {
        *this = *this - other;
    }
    return *this;
}

template <typename T>
bool Set<T>::operator==(const Set& other) const {
    if (size() != other.size() || elements_.size() != other.elements_.size()) {
        return false;
    }
    for (const auto& item : elements_) {
        if (!other.contains(item)) {
            return false;
        }
    }
    for (const auto& item : nested_) {
        if (!other.contains(item)) {
            return false;
        }
    }
    return true;
}

template <typename T>
bool Set<T>::operator!=(const Set& other) const {
    return !(*this == other);
}

template <typename T>
Set<Set<T>> Set<T>::powerSet() const {
    Set<Set<T>> result;
    result.add(Set<T>{});
    for (const auto& item : elements_) {
        extendPowerSetWithAtom(result, item);
    }
    for (const auto& item : nested_) {
        extendPowerSetWithNestedSet(result, item);
    }
    return result;
}

template <typename T>
Set<T> Set<T>::fromString(const std::string& source) {
    std::istringstream input(source);
    Set result;
    if (!(input >> result)) {
        throw std::invalid_argument("Некорректная запись множества");
    }
    input >> std::ws;
    if (input.peek() != std::char_traits<char>::eof()) {
        throw std::invalid_argument("После множества обнаружены лишние символы");
    }
    return result;
}

template <typename T>
void Set<T>::writeSeparator(std::ostream& out, bool& first) {
    if (!first) {
        out << ", ";
    }
    first = false;
}

template <typename T>
bool Set<T>::readContent(std::istream& source, Set& parsed) {
    std::string token;
    std::size_t nestedDepth = 0;
    bool hasPreviousElement = false;
    char current = '\0';
    bool finished = false;

    while (source.get(current)) {
        if (!processCharacter(current, source, parsed, token,
                              nestedDepth, hasPreviousElement, finished)) {
            return false;
        }
        if (finished) {
            return true;
        }
    }
    source.setstate(std::ios::failbit);
    return false;
}

template <typename T>
bool Set<T>::processCharacter(char current, std::istream& source, Set& parsed,
                              std::string& token, std::size_t& nestedDepth,
                              bool& hasPreviousElement, bool& finished) {
    if (current == '}' && nestedDepth == 0) {
        finished = true;
        return finishContent(source, parsed, token, hasPreviousElement);
    }
    if (current == ',' && nestedDepth == 0) {
        if (!parsed.parseToken(token, source)) {
            return false;
        }
        token.clear();
        hasPreviousElement = true;
        return true;
    }
    updateNestedDepth(current, nestedDepth);
    token.push_back(current);
    return true;
}

template <typename T>
bool Set<T>::finishContent(std::istream& source, Set& parsed,
                           const std::string& token, bool hasPreviousElement) {
    if (!trim(token).empty()) {
        return parsed.parseToken(token, source);
    }
    if (hasPreviousElement) {
        source.setstate(std::ios::failbit);
        return false;
    }
    return true;
}

template <typename T>
void Set<T>::updateNestedDepth(char current, std::size_t& depth) {
    if (current == '{') {
        ++depth;
    } else if (current == '}' && depth > 0) {
        --depth;
    }
}

template <typename T>
std::string Set<T>::trim(const std::string& value) {
    const auto first = value.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) {
        return {};
    }
    const auto last = value.find_last_not_of(" \t\r\n");
    return value.substr(first, last - first + 1);
}

template <typename T>
bool Set<T>::parseToken(const std::string& raw, std::istream& source) {
    const std::string token = trim(raw);
    if (token.empty()) {
        source.setstate(std::ios::failbit);
        return false;
    }
    return parseValue(token, source);
}

template <typename T>
bool Set<T>::parseValue(const std::string& token, std::istream& source) {
    if (token.front() == '{' && !IsSetType<T>::value) {
        return parseNestedSet(token, source);
    }
    return parseAtomicValue(token, source);
}

template <typename T>
bool Set<T>::parseNestedSet(const std::string& token, std::istream& source) {
    std::istringstream parser(token);
    Set<T> nested;
    if (!(parser >> nested)) {
        source.setstate(std::ios::failbit);
        return false;
    }
    parser >> std::ws;
    if (!parser.eof()) {
        source.setstate(std::ios::failbit);
        return false;
    }
    add(nested);
    return true;
}

template <typename T>
bool Set<T>::parseAtomicValue(const std::string& token, std::istream& source) {
    if constexpr (std::is_same_v<T, std::string>) {
        add(token);
        return true;
    }

    std::istringstream parser(token);
    T value{};
    if (!(parser >> value)) {
        source.setstate(std::ios::failbit);
        return false;
    }
    parser >> std::ws;
    if (!parser.eof()) {
        source.setstate(std::ios::failbit);
        return false;
    }
    add(std::move(value));
    return true;
}

template <typename T>
void Set<T>::extendPowerSetWithAtom(Set<Set<T>>& result, const T& item) const {
    Set<Set<T>> expanded;
    for (const auto& subset : result.elements_) {
        Set<T> extended(subset);
        extended.add(item);
        expanded.add(std::move(extended));
    }
    result += expanded;
}

template <typename T>
void Set<T>::extendPowerSetWithNestedSet(Set<Set<T>>& result, const Set<T>& item) const {
    Set<Set<T>> expanded;
    for (const auto& subset : result.elements_) {
        Set<T> extended(subset);
        extended.add(item);
        expanded.add(std::move(extended));
    }
    result += expanded;
}

#endif // LAB1_SET_TPP