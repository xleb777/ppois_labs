#include "Set.h"
#include "Vector.h"

#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <type_traits>

#ifdef _WIN32
#include <windows.h>
#endif

namespace {
int readInt(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            throw std::runtime_error("Ввод завершён.");
        }
        std::istringstream parser(line);
        int value = 0;
        if ((parser >> value) && (parser >> std::ws).eof()) {
            return value;
        }
        std::cout << "Введите целое число.\n";
    }
}

double readDouble(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        std::string line;
        if (!std::getline(std::cin, line)) {
            throw std::runtime_error("Ввод завершён.");
        }
        std::istringstream parser(line);
        double value = 0.0;
        if ((parser >> value) && (parser >> std::ws).eof()) {
            return value;
        }
        std::cout << "Введите число.\n";
    }
}

std::string readLine(const std::string& prompt) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        throw std::runtime_error("Ввод завершён.");
    }
    return line;
}

Vector readVector(const std::string& name) {
    while (true) {
        const std::string line = readLine(
            "Вектор " + name + " (x1 y1 z1 x2 y2 z2): ");
        std::istringstream parser(line);
        Vector value;
        if ((parser >> value) && (parser >> std::ws).eof()) {
            return value;
        }
        std::cout << "Нужно ввести ровно шесть чисел.\n";
    }
}

void printVectorComparison(const Vector& first, const Vector& second) {
    if (first == second) {
        std::cout << "Векторы равны по направляющим компонентам.\n";
    } else {
        std::cout << "Векторы различаются. ";
        if (first > second) {
            std::cout << "Первый длиннее второго.\n";
        } else if (first < second) {
            std::cout << "Второй длиннее первого.\n";
        } else {
            std::cout << "Длины векторов равны.\n";
        }
    }
}

void vectorMenu() {
    const Vector first = readVector("A");
    const Vector second = readVector("B");
    std::cout << "A = " << first << ", |A| = " << first.length() << '\n';
    std::cout << "B = " << second << ", |B| = " << second.length() << '\n';
    std::cout << "A + B = " << first + second << '\n';
    std::cout << "A - B = " << first - second << '\n';
    std::cout << "A * B (векторное произведение) = " << first * second << '\n';
    printVectorComparison(first, second);

    const double scalar = readDouble("Множитель для A: ");
    std::cout << "A * " << scalar << " = " << first * scalar << '\n';
    const double divisor = readDouble("Делитель для A: ");
    try {
        std::cout << "A / " << divisor << " = " << first / divisor << '\n';
        std::cout << "cos(A, B) = " << (first ^ second) << '\n';
    } catch (const std::exception& error) {
        std::cout << "Операция невозможна: " << error.what() << '\n';
    }
}

template <typename T>
T parseSetElement(const std::string& line) {
    if constexpr (std::is_same_v<T, int>) {
        std::istringstream parser(line);
        int value = 0;
        if ((parser >> value) && (parser >> std::ws).eof()) {
            return value;
        }
        throw std::invalid_argument("Ожидается целое число");
    } else if constexpr (IsSetType<T>::value) {
        return T::fromString(line);
    } else if constexpr (std::is_same_v<T, std::string>) {
        return line;
    } else {
        throw std::invalid_argument("Тип элемента не поддерживается консольным меню");
    }
}

enum class SetElementOperation {
    Search,
    Add,
    Remove
};

template <typename T>
void applyNestedElementOperation(Set<T>& set, const std::string& line,
                                 SetElementOperation operation) {
    const Set<T> nested = Set<T>::fromString(line);
    if (operation == SetElementOperation::Search) {
        std::cout << (set.contains(nested)
            ? "Элемент найден.\n" : "Элемент не найден.\n");
    } else if (operation == SetElementOperation::Add) {
        set.add(nested);
        std::cout << "Вложенное множество добавлено.\n";
    } else {
        std::cout << (set.remove(nested)
            ? "Вложенное множество удалено.\n"
            : "Вложенное множество не найдено.\n");
    }
}

template <typename T>
void applyAtomicElementOperation(Set<T>& set, const std::string& line,
                                 SetElementOperation operation) {
    const T item = parseSetElement<T>(line);
    if (operation == SetElementOperation::Search) {
        std::cout << (set[item] ? "Элемент найден.\n" : "Элемент не найден.\n");
    } else if (operation == SetElementOperation::Add) {
        set.add(item);
        std::cout << "Элемент добавлен.\n";
    } else {
        std::cout << (set.remove(item)
            ? "Элемент удалён.\n" : "Элемент не найден.\n");
    }
}

template <typename T>
void setElementAction(Set<T>& set, SetElementOperation operation) {
    const std::string line = readLine("Введите элемент или вложенное множество: ");
    if constexpr (!IsSetType<T>::value) {
        if (!line.empty() && line.front() == '{') {
            applyNestedElementOperation(set, line, operation);
            return;
        }
    }
    applyAtomicElementOperation(set, line, operation);
}

template <typename T>
Set<T> readSet(const std::string& name) {
    return Set<T>::fromString(readLine("Введите " + name + ": "));
}

void displaySetMenu(const std::string& title) {
    std::cout << "\n--- " << title << " ---\n"
              << "1. Ввести A\n2. Ввести B\n3. Показать A и B\n"
              << "4. Объединение\n5. Пересечение\n6. Разность\n"
              << "7. Проверить принадлежность элемента A\n"
              << "8. Добавить элемент в A\n9. Удалить элемент из A\n"
              << "10. Мощность и булеан A\n0. Назад\n";
}

template <typename T>
void handleSetChoice(int choice, Set<T>& first, Set<T>& second) {
    switch (choice) {
        case 1: first = readSet<T>("A"); break;
        case 2: second = readSet<T>("B"); break;
        case 3: std::cout << "A = " << first << "\nB = " << second << '\n'; break;
        case 4: std::cout << "A + B = " << first + second << '\n'; break;
        case 5: std::cout << "A * B = " << first * second << '\n'; break;
        case 6: std::cout << "A - B = " << first - second << '\n'; break;
        case 7: setElementAction(first, SetElementOperation::Search); break;
        case 8: setElementAction(first, SetElementOperation::Add); break;
        case 9: setElementAction(first, SetElementOperation::Remove); break;
        case 10:
            std::cout << "|A| = " << first.cardinality()
                      << "\nP(A) = " << first.powerSet() << '\n';
            break;
        default: std::cout << "Нет такого пункта меню.\n"; break;
    }
}

template <typename T>
void setMenu(const std::string& title) {
    Set<T> first;
    Set<T> second;
    while (true) {
        displaySetMenu(title);
        const int choice = readInt("Ваш выбор: ");
        if (choice == 0) return;
        try {
            handleSetChoice(choice, first, second);
        } catch (const std::exception& error) {
            std::cout << "Ошибка: " << error.what() << '\n';
        }
    }
}

} // namespace

int runMainMenu() {
    while (true) {
        std::cout << "\n=== ГЛАВНОЕ МЕНЮ ===\n"
                  << "1. Трёхмерные векторы\n"
                  << "2. Множества целых чисел\n"
                  << "3. Вложенные множества\n"
                  << "0. Выход\n";
        const int choice = readInt("Ваш выбор: ");
        if (choice == 0) {
            break;
        }
        if (choice == 1) {
            vectorMenu();
        } else if (choice == 2) {
            setMenu<int>("МНОЖЕСТВА ЦЕЛЫХ ЧИСЕЛ");
        } else if (choice == 3) {
            setMenu<Set<int>>("ВЛОЖЕННЫЕ МНОЖЕСТВА");
        } else {
            std::cout << "Нет такого пункта меню.\n";
        }
    }
    return 0;
}

int main() {
#ifdef _WIN32
    // The source file and string literals are UTF-8 (MSVC /utf-8).
    // Switch the Windows console code pages as well, so Russian text is visible.
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
#endif
    std::cout << "Лабораторная работа №1: вектор и теория множеств\n";
    try {
        runMainMenu();
    } catch (const std::exception& error) {
        std::cerr << "Завершение: " << error.what() << '\n';
        return 1;
    }
    std::cout << "Работа завершена.\n";
    return 0;
}
