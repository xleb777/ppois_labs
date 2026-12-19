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
    Set(std::initializer_list<T> values);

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
    bool contains(const T& value) const;
    /** @brief Проверяет наличие вложенного множества. */
    bool contains(const Set& value) const;

    /** @brief Проверяет принадлежность обычного элемента множеству. */
    bool operator[](const T& value) const;
    /** @brief Проверяет принадлежность вложенного множества. */
    bool operator[](const Set& value) const;

    /** @brief Добавляет обычный элемент, если его ещё нет. */
    void add(const T& value);
    /** @brief Добавляет перемещаемый обычный элемент, если его ещё нет. */
    void add(T&& value);
    /** @brief Добавляет вложенное множество, если его ещё нет. */
    void add(const Set& value);

    /** @brief Удаляет обычный элемент; false означает, что он не найден. */
    bool remove(const T& value);
    /** @brief Удаляет вложенное множество; false означает, что оно не найдено. */
    bool remove(const Set& value);

    /** @brief Удаляет все обычные и вложенные элементы. */
    void clear() noexcept;

    /** @brief Проверяет, пусто ли множество. */
    bool isEmpty() const noexcept;
    /** @brief Возвращает общую мощность множества. */
    size_type cardinality() const noexcept;
    /** @brief Возвращает количество обычных и вложенных элементов. */
    size_type size() const noexcept;
    /** @brief Возвращает количество вложенных множеств на текущем уровне. */
    size_type nestedSize() const noexcept;

    /** @brief Итератор по обычным элементам типа T. */
    const_iterator begin() const noexcept;
    /** @brief Итератор за последним обычным элементом. */
    const_iterator end() const noexcept;
    /** @brief Итератор по вложенным множествам текущего уровня. */
    nested_const_iterator nestedBegin() const noexcept;
    /** @brief Итератор за последним вложенным множеством. */
    nested_const_iterator nestedEnd() const noexcept;

    /** @brief Строит объединение двух множеств. */
    Set operator+(const Set& other) const;
    /** @brief Выполняет объединение с присваиванием. */
    Set& operator+=(const Set& other);

    /** @brief Строит пересечение множеств. */
    Set operator*(const Set& other) const;
    /** @brief Выполняет пересечение с присваиванием. */
    Set& operator*=(const Set& other);

    /** @brief Строит разность множеств. */
    Set operator-(const Set& other) const;
    /** @brief Выполняет разность с присваиванием. */
    Set& operator-=(const Set& other);

    /** @brief Сравнивает множества без учёта порядка элементов. */
    bool operator==(const Set& other) const;
    /** @brief Проверяет неравенство множеств. */
    bool operator!=(const Set& other) const;

    /** @brief Строит булеан — множество всех подмножеств. */
    Set<Set<T>> powerSet() const;

    /** @brief Создаёт множество из строки с произвольной вложенностью. */
    static Set fromString(const std::string& source);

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

    static void writeSeparator(std::ostream& out, bool& first);
    static bool readContent(std::istream& source, Set& parsed);
    static bool processCharacter(char current, std::istream& source, Set& parsed,
                                 std::string& token, std::size_t& nestedDepth,
                                 bool& hasPreviousElement, bool& finished);
    static bool finishContent(std::istream& source, Set& parsed,
                              const std::string& token, bool hasPreviousElement);
    static void updateNestedDepth(char current, std::size_t& depth);
    static std::string trim(const std::string& value);

    bool parseToken(const std::string& raw, std::istream& source);
    bool parseValue(const std::string& token, std::istream& source);
    bool parseNestedSet(const std::string& token, std::istream& source);
    bool parseAtomicValue(const std::string& token, std::istream& source);

    void extendPowerSetWithAtom(Set<Set<T>>& result, const T& item) const;
    void extendPowerSetWithNestedSet(Set<Set<T>>& result, const Set<T>& item) const;
};


#endif // LAB1_SET_H