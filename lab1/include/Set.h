#ifndef LAB1_SET_H
#define LAB1_SET_H

#include <algorithm>
#include <cstddef>
#include <initializer_list>
#include <istream>
#include <ostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

template <typename T>
class Set;

template <typename T>
struct IsSetType : std::false_type {};

template <typename T>
struct IsSetType<Set<T>> : std::true_type {};

/**
 * @brief Неориентированное канторовское множество без повторяющихся элементов.
 *
 * Множество хранит обычные элементы типа T и вложенные множества отдельно.
 * Порядок добавления не влияет на равенство. Вложенность может быть
 * произвольной; например, Set<std::string> представляет как атомы, так и
 * множества строк на одном уровне.
 *
 * @tparam T Тип атомарных элементов. Для потокового ввода и вывода тип должен
 * поддерживать соответствующие операторы (std::string разбирается как токен).
 */
template <typename T>
class Set {
public:
    using value_type = T;
    using size_type = std::size_t;
    using const_iterator = typename std::vector<T>::const_iterator;
    using nested_const_iterator = typename std::vector<Set<T>>::const_iterator;

    /** @brief Создаёт пустое множество. */
    Set() = default;

    /** @brief Создаёт множество из списка инициализации, удаляя повторы. */
    Set(std::initializer_list<T> values) {
        for (const auto& value : values) {
            add(value);
        }
    }

    /** @brief Конструктор копирования. */
    Set(const Set&) = default;
    /** @brief Оператор присваивания копированием. */
    Set& operator=(const Set&) = default;
    /** @brief Конструктор перемещения. */
    Set(Set&&) noexcept = default;
    /** @brief Оператор присваивания перемещением. */
    Set& operator=(Set&&) noexcept = default;
    /** @brief Деструктор. Памятью управляют стандартные контейнеры. */
    ~Set() = default;

    /** @brief Проверяет наличие обычного элемента. */
    bool contains(const T& value) const {
        return std::find(elements_.begin(), elements_.end(), value) != elements_.end();
    }

    /** @brief Проверяет наличие вложенного множества. */
    bool contains(const Set& value) const {
        return std::find(nested_.begin(), nested_.end(), value) != nested_.end();
    }

    /** @brief Проверяет принадлежность обычного элемента множеству. */
    bool operator[](const T& value) const { return contains(value); }
    /** @brief Проверяет принадлежность вложенного множества. */
    bool operator[](const Set& value) const { return contains(value); }

    /** @brief Добавляет обычный элемент, если его ещё нет. */
    void add(const T& value) {
        if (!contains(value)) {
            elements_.push_back(value);
        }
    }

    /** @brief Добавляет перемещаемый обычный элемент, если его ещё нет. */
    void add(T&& value) {
        if (!contains(value)) {
            elements_.push_back(std::move(value));
        }
    }

    /** @brief Добавляет вложенное множество, если его ещё нет. */
    void add(const Set& value) {
        if (!contains(value)) {
            nested_.push_back(value);
        }
    }

    /** @brief Удаляет обычный элемент; false означает, что он не найден. */
    bool remove(const T& value) {
        const auto found = std::find(elements_.begin(), elements_.end(), value);
        if (found == elements_.end()) {
            return false;
        }
        elements_.erase(found);
        return true;
    }

    /** @brief Удаляет вложенное множество; false означает, что оно не найдено. */
    bool remove(const Set& value) {
        const auto found = std::find(nested_.begin(), nested_.end(), value);
        if (found == nested_.end()) {
            return false;
        }
        nested_.erase(found);
        return true;
    }

    /** @brief Удаляет все обычные и вложенные элементы. */
    void clear() noexcept {
        elements_.clear();
        nested_.clear();
    }

    /** @brief Проверяет, пусто ли множество. */
    bool isEmpty() const noexcept { return elements_.empty() && nested_.empty(); }
    /** @brief Возвращает общую мощность множества. */
    size_type cardinality() const noexcept { return size(); }
    /** @brief Возвращает количество обычных и вложенных элементов. */
    size_type size() const noexcept { return elements_.size() + nested_.size(); }
    /** @brief Возвращает количество вложенных множеств на текущем уровне. */
    size_type nestedSize() const noexcept { return nested_.size(); }

    /** @brief Итератор по обычным элементам типа T. */
    const_iterator begin() const noexcept { return elements_.cbegin(); }
    /** @brief Итератор за последним обычным элементом. */
    const_iterator end() const noexcept { return elements_.cend(); }
    /** @brief Итератор по вложенным множествам текущего уровня. */
    nested_const_iterator nestedBegin() const noexcept { return nested_.cbegin(); }
    /** @brief Итератор за последним вложенным множеством. */
    nested_const_iterator nestedEnd() const noexcept { return nested_.cend(); }

    /** @brief Строит объединение двух множеств. */
    Set operator+(const Set& other) const {
        Set result(*this);
        result += other;
        return result;
    }

    /** @brief Выполняет объединение с присваиванием. */
    Set& operator+=(const Set& other) {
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

    /** @brief Строит пересечение множеств. */
    Set operator*(const Set& other) const {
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

    /** @brief Выполняет пересечение с присваиванием. */
    Set& operator*=(const Set& other) {
        if (this != &other) {
            *this = *this * other;
        }
        return *this;
    }

    /** @brief Строит разность множеств. */
    Set operator-(const Set& other) const {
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

    /** @brief Выполняет разность с присваиванием. */
    Set& operator-=(const Set& other) {
        if (this == &other) {
            clear();
        } else {
            *this = *this - other;
        }
        return *this;
    }

    /** @brief Сравнивает множества без учёта порядка элементов. */
    bool operator==(const Set& other) const {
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

    /** @brief Проверяет неравенство множеств. */
    bool operator!=(const Set& other) const { return !(*this == other); }

    /** @brief Строит булеан — множество всех подмножеств. */
    Set<Set<T>> powerSet() const {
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

    /** @brief Создаёт множество из строки с произвольной вложенностью. */
    static Set fromString(const std::string& source) {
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

    /** @brief Записывает атомарные и вложенные элементы в фигурных скобках. */
    friend std::ostream& operator<<(std::ostream& out, const Set& set) {
        out << '{';
        bool first = true;
        for (const auto& item : set.elements_) {
            writeSeparator(out, first);
            out << item;
        }
        for (const auto& item : set.nested_) {
            writeSeparator(out, first);
            out << item;
        }
        return out << '}';
    }

    /**
     * @brief Читает множество, поддерживая смешанные атомарные и вложенные элементы.
     *
     * Некорректный ввод не изменяет уже существующее значение множества.
     */
    friend std::istream& operator>>(std::istream& in, Set& set) {
        in >> std::ws;
        char opening = '\0';
        if (!in.get(opening) || opening != '{') {
            in.setstate(std::ios::failbit);
            return in;
        }

        Set parsed;
        if (readContent(in, parsed)) {
            set = std::move(parsed);
        }
        return in;
    }

private:
    template <typename>
    friend class Set;

    std::vector<T> elements_;
    std::vector<Set<T>> nested_;

    static void writeSeparator(std::ostream& out, bool& first) {
        if (!first) {
            out << ", ";
        }
        first = false;
    }

    static bool readContent(std::istream& source, Set& parsed) {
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

    static bool processCharacter(char current, std::istream& source, Set& parsed,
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

    static bool finishContent(std::istream& source, Set& parsed,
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

    static void updateNestedDepth(char current, std::size_t& depth) {
        if (current == '{') {
            ++depth;
        } else if (current == '}' && depth > 0) {
            --depth;
        }
    }

    static std::string trim(const std::string& value) {
        const auto first = value.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) {
            return {};
        }
        const auto last = value.find_last_not_of(" \t\r\n");
        return value.substr(first, last - first + 1);
    }

    bool parseToken(const std::string& raw, std::istream& source) {
        const std::string token = trim(raw);
        if (token.empty()) {
            source.setstate(std::ios::failbit);
            return false;
        }
        return parseValue(token, source);
    }

    bool parseValue(const std::string& token, std::istream& source) {
        if (token.front() == '{' && !IsSetType<T>::value) {
            return parseNestedSet(token, source);
        }
        return parseAtomicValue(token, source);
    }

    bool parseNestedSet(const std::string& token, std::istream& source) {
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

    bool parseAtomicValue(const std::string& token, std::istream& source) {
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

    void extendPowerSetWithAtom(Set<Set<T>>& result, const T& item) const {
        Set<Set<T>> expanded;
        for (const auto& subset : result.elements_) {
            Set<T> extended(subset);
            extended.add(item);
            expanded.add(std::move(extended));
        }
        result += expanded;
    }

    void extendPowerSetWithNestedSet(Set<Set<T>>& result, const Set<T>& item) const {
        Set<Set<T>> expanded;
        for (const auto& subset : result.elements_) {
            Set<T> extended(subset);
            extended.add(item);
            expanded.add(std::move(extended));
        }
        result += expanded;
    }
};

#endif // LAB1_SET_H
