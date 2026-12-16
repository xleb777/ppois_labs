#include "sports_club/SportsClub.hpp"

#include <exception>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif


namespace {

void print_menu() {
    std::cout << "\n=== Спортивный клуб ===\n"
              << "1. Зарегистрировать участника\n"
              << "2. Показать участников\n"
              << "3. Добавить тренировку\n"
              << "4. Купить абонемент\n"
              << "5. Записать участника на тренировку\n"
              << "6. Принять платёж\n"
              << "7. Отметить посещение\n"
              << "8. Показать отчёт\n"
              << "9. Отметить выход из клуба\n"
              << "0. Выход\n"
              << "Выберите действие: ";
}

int read_int(const std::string& prompt) {
    int value = 0;
    std::cout << prompt;
    if (!(std::cin >> value)) throw std::runtime_error("Ожидалось целое число");
    return value;
}

double read_double(const std::string& prompt) {
    double value = 0.0;
    std::cout << prompt;
    if (!(std::cin >> value)) throw std::runtime_error("Ожидалось число");
    return value;
}

std::string read_line(const std::string& prompt) {
    std::string value;
    std::cout << prompt;
    std::getline(std::cin >> std::ws, value);
    return value;
}

}  // namespace

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
#endif
    try {
        sports_club::SportsClub club("Атлет", 30);
        bool running = true;
        while (running) {
            try {
                print_menu();
                const int choice = read_int("");
                switch (choice) {
                    case 1: {
                        const auto name = read_line("Имя: ");
                        const auto email = read_line("Электронная почта: ");
                        std::cout << "Создан участник №" << club.register_member(name, email) << '\n';
                        break;
                    }
                    case 2:
                        for (const auto& member : club.members()) {
                            std::cout << member.id << ". " << member.name << " (" << member.email << ")"
                                      << (member.active ? " [активен]" : " [неактивен]") << '\n';
                        }
                        break;
                    case 3: {
                        const auto title = read_line("Название тренировки: ");
                        const int start = read_int("Начало в минутах от полуночи: ");
                        const int duration = read_int("Длительность в минутах: ");
                        const int capacity = read_int("Вместимость: ");
                        std::cout << "Создана тренировка №" << club.create_session(title, start, duration, capacity) << '\n';
                        break;
                    }
                    case 4: {
                        const int member_id = read_int("ID участника: ");
                        const double price = read_double("Цена за месяц: ");
                        const int days = read_int("Длительность в днях: ");
                        const int visits = read_int("Лимит посещений (0 — безлимит): ");
                        club.buy_membership(member_id, {"Стандарт", price, days, visits}, 0);
                        std::cout << "Абонемент оформлен.\n";
                        break;
                    }
                    case 5: {
                        const int member_id = read_int("ID участника: ");
                        const int session_id = read_int("ID тренировки: ");
                        const int day = read_int("День (целое число): ");
                        const auto booking = club.book_session(member_id, session_id, day);
                        std::cout << "Запись №" << booking.id << " подтверждена.\n";
                        break;
                    }
                    case 6: {
                        const int member_id = read_int("ID участника: ");
                        const double amount = read_double("Сумма: ");
                        const auto payment = club.collect_payment(member_id, amount);
                        std::cout << "Платёж №" << payment.id << " принят.\n";
                        break;
                    }
                    case 7: {
                        const int member_id = read_int("ID участника: ");
                        const int day = read_int("День: ");
                        const int minute = read_int("Минута с начала дня: ");
                        const auto checkin = club.check_in(member_id, day, minute);
                        std::cout << "Посещение зарегистрировано: участник " << checkin.member->id << ".\n";
                        break;
                    }
                    case 8:
                        std::cout << club.report() << '\n';
                        break;
                    case 9:
                        club.check_out();
                        std::cout << "Выход зарегистрирован.\n";
                        break;
                    case 0:
                        running = false;
                        break;
                    default:
                        std::cout << "Неизвестный пункт меню.\n";
                        break;
                }
            } catch (const std::exception& error) {
                std::cout << "Ошибка: " << error.what() << '\n';
                if (std::cin.eof()) {
                    running = false;
                } else if (!std::cin) {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                }
            }
        }
    } catch (const std::exception& error) {
        std::cerr << "Не удалось запустить приложение: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
