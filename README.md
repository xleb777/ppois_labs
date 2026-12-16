# Лабораторная работа №2 — «Спортивный клуб»

**Предмет:** ППОИС · **Язык:** C++17 · **Сборка:** CMake · **Тесты:** собственный unit-test runner · **Документация:** Doxygen.

В проекте реализована предметная область спортивного клуба: участники и абонементы, платежи, расписание и бронирования, тренировки и посещения, спортивные команды и соревнования, помещения и инвентарь, персонал, обратная связь и отчётность. Приложение запускается из консоли и предоставляет меню для основных операций клуба.

## 1. Соответствие требованиям задания

Основные требования проверяются скриптом `tools/check_structure.py`. Проверка анализирует реальные объявления в заголовках, а не значения, вручную вписанные в README.

| Требование | Минимум | В проекте |
|---|---:|---:|
| Классы | 50 | **75** |
| Поля | 150 | **226** |
| Содержательные методы | 100 | **149** |
| Прямые ассоциации между объектами | 30 | **49** |
| Собственные производные исключения | 12 | **12** |
| Один класс в одном файле | обязательно | **выполнено: 75 файлов с классами** |
| Покрытие тестами | более 90% | **более 99% по локальному отчёту GCC `gcov`**; CI повторно проверяет порог `gcovr --fail-under-line 90` |

Проверить количественные показатели локально:

```bash
cd lab2
python3 tools/check_structure.py
```

Ожидаемый итог — 75 классов, 226 полей, 149 методов, 49 прямых ассоциаций и 12 производных пользовательских исключений. Скрипт также проверяет, что имя файла совпадает с именем класса и каждый файл содержит ровно одно объявление класса.

### Принцип связей между классами

Связи между сущностями представлены **не внешними ID, строками или обращением к общей таблице**, а прямыми C++-ссылками и указателями на связанные объекты. Примеры:

- `Membership::member` имеет тип `Member*` — абонемент относится к конкретному объекту участника.
- `Reservation::member` и `Reservation::session` имеют типы `Member*` и `TrainingSession*` — бронирование напрямую знает участника и тренировку.
- `Payment::member` имеет тип `Member*` — платёж хранит ссылку на плательщика.
- `TrainingSession::participants` — коллекция `Member*`, а не список идентификаторов.
- `Coach::specialization` и `Team::sport` указывают на объекты `Sport`; тренер и команда работают с тем же объектом вида спорта.
- `Team::athletes` хранит реальные объекты `Athlete`.
- `GymHall::sport` связывает зал с объектом вида спорта; `Branch::halls` хранит принадлежащие филиалу объекты залов.
- `TrainingGoal::metric` указывает на `FitnessMetric`; `MaintenanceRecord::equipment` — на `Equipment`.
- `Ranking::points` хранит пары «указатель на `Athlete` + начисленные очки», а не имя спортсмена.
- `AuditEntry::responsible` связывает запись аудита с объектом сотрудника; имя автора берётся из этого объекта, а не копируется в строку.
- `ExerciseSet::exercise` указывает на объект `Exercise`; `Tournament::teams` содержит объекты `Team`.
- `Match::home_team` и `Match::away_team` указывают на объекты команд, участвующих в матче.

ID используются как идентификатор самой сущности и на границе консольного интерфейса. Например, пользователь выбирает `session_id`, фасад `SportsClub` находит соответствующий объект в `Schedule`, после чего в бронировании сохраняется `TrainingSession*`. ID не заменяет ассоциацию между объектами.

Указатели в модели являются **невладеющими**: они не удаляют объекты. Владелец сущности отвечает за время жизни связанных объектов. Фасад хранит участников в `std::deque<Member>`, а расписание — тренировки в `std::deque<TrainingSession>`; добавление элементов в эти контейнеры не перемещает уже существующие элементы. `SportsClub` запрещено копировать и перемещать, чтобы не нарушать внутренние связи. Для объектов, создаваемых вне фасада (например, `Exercise`, `Athlete`, `Team`, `Sport`, `FitnessMetric` и `Equipment`), вызывающий код должен обеспечить, чтобы они жили дольше использующих их связей.

### Объектная модель и роли ключевых компонентов

`SportsClub` — фасад сценариев приложения. Он принимает команды консольного пользователя, валидирует идентификаторы, находит реальные объекты и передаёт ссылки сервисам и сущностям. `Schedule` владеет тренировками и обеспечивает поиск и контроль расписания. `MembershipService`, `PaymentService` и `ScheduleService` отделяют операции абонементов, платежей и бронирования от консольного интерфейса. Остальные классы моделируют конкретные сущности, правила и отчёты соответствующих частей спортивного клуба.

### Ключевой сценарий: от участника до бронирования

1. `SportsClub::register_member()` создаёт `Member` и помещает его в `std::deque<Member>`. Фасад остаётся владельцем объекта участника.
2. `MembershipService::create()` создаёт объект `Membership`, записывает в `Membership::member` адрес конкретного `Member` и копирует тариф `MembershipPlan` как часть абонемента.
3. `SportsClub::create_session()` передаёт тренировку в `Schedule`. Расписание владеет объектами `TrainingSession` в `std::deque<TrainingSession>`.
4. `SportsClub::book_session()` принимает ID только как пользовательский ключ поиска. Он находит реальный объект `Member`, проверяет абонемент и вызывает `ScheduleService::reserve()`.
5. `ScheduleService` получает `TrainingSession&` из `Schedule`, добавляет туда `Member*`, а созданный `Reservation` хранит оба адреса: `Member*` и `TrainingSession*`.
6. При изменении имени участника его новое значение видно одновременно через `SportsClub::members()`, `Reservation::member`, `Membership::member` и `TrainingSession::participants`, так как это один объект, а не несколько копий.

Этот сценарий демонстрируется в `sports_club_end_to_end_behaviour` и `direct_associations_are_live_objects`. Тест дополнительно добавляет много участников и тренировок после создания бронирования и проверяет, что ссылки на исходные объекты остаются валидными.

## 2. Структура проекта

```text
lab2/
├── CMakeLists.txt
├── Makefile
├── Doxyfile
├── README.md
├── .clang-format
├── include/sports_club/
│   ├── SportsClub.hpp             # фасад приложения: один класс
│   ├── domain.hpp                 # umbrella-header доменной модели
│   ├── exceptions.hpp             # umbrella-header исключений
│   ├── domain/                    # по одному классу в каждом .hpp
│   └── exceptions/                # по одному исключению в каждом .hpp
├── src/club.cpp                   # реализация фасада
├── app/main.cpp                   # консольное меню
├── tests/test_main.cpp            # модульные и сценарные тесты
└── tools/
    ├── check_structure.py         # проверка количества классов/полей/методов/связей
    ├── generate_class_index.py    # генератор таблицы классов README
    └── open_docs.py               # открытие HTML-документации
```

`domain.hpp` и `exceptions.hpp` — только агрегирующие заголовки (`#include`), в них нет объявлений классов. Файлы предметной области расположены в `include/sports_club/domain/`, файлы исключений — в `include/sports_club/exceptions/`. Полная таблица в разделе 8 содержит ссылку на каждый из 75 файлов.

## 3. Требования к окружению

- CMake **3.16** или новее.
- Компилятор с поддержкой **C++17**: GCC 9+, Clang 10+ или Visual Studio 2019+ (MSVC).
- Python 3.8+ — структурный checker и вспомогательные скрипты.
- Для форматирования: `clang-format`.
- Для статического анализа: `cppcheck`.
- Для проверки покрытия: `gcovr` и GCC (`gcov`).
- Для HTML-документации: `doxygen`.

Для обычной сборки обязательны только CMake и C++17-компилятор. Остальные инструменты нужны для соответствующих проверок и генерации документации.

## 4. Сборка и запуск из консоли

Все команды ниже выполняются из корня репозитория (из папки, содержащей каталог `lab2`), если явно не указано обратное.

### Linux

Установить инструменты (Ubuntu/Debian):

```bash
sudo apt-get update
sudo apt-get install -y cmake g++ make python3 clang-format cppcheck gcovr doxygen
```

Сконфигурировать Debug-сборку и собрать приложение с тестами:

```bash
cmake -S lab2 -B build/lab2 -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON
cmake --build build/lab2 --parallel
```

Запустить консольное приложение:

```bash
./build/lab2/sports_club
```

Запустить все тесты:

```bash
ctest --test-dir build/lab2 --output-on-failure
```

Запустить тестовый исполняемый файл напрямую:

```bash
./build/lab2/sports_club_tests
```

### macOS

Установить Xcode Command Line Tools и Homebrew-пакеты:

```bash
xcode-select --install
brew install cmake llvm cppcheck gcovr doxygen python
```

Если `clang-format` не находится по имени, используйте версию из Homebrew, например `$(brew --prefix llvm)/bin/clang-format`.

Сборка и запуск:

```bash
cmake -S lab2 -B build/lab2 -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON
cmake --build build/lab2 --parallel
./build/lab2/sports_club
ctest --test-dir build/lab2 --output-on-failure
```

### Windows (PowerShell, Visual Studio Build Tools)

Установить Visual Studio 2019/2022 с компонентом **Desktop development with C++**, CMake и Python 3. Команды выполнять в Developer PowerShell for VS:

```powershell
cmake -S lab2 -B build/lab2 -DBUILD_TESTING=ON
cmake --build build/lab2 --config Debug --parallel
.\build\lab2\Debug\sports_club.exe
ctest --test-dir build/lab2 -C Debug --output-on-failure
.\build\lab2\Debug\sports_club_tests.exe
```

У Visual Studio генератор многоконфигурационный, поэтому конфигурация (`Debug`/`Release`) задаётся при `cmake --build` через `--config`, а для CTest — через `-C`.

## 5. Тестирование и покрытие

Unit-тесты проверяют корректные и ошибочные сценарии участников, абонементов, платежей, бронирования, расписания, посещений, соревнований, оборудования, связей между объектами и исключений. В `tests/test_main.cpp` находятся 30 независимых групп тестовых сценариев; `ctest` запускает единый тестовый исполняемый файл.

Обычный запуск:

```bash
cmake -S lab2 -B build/lab2 -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON
cmake --build build/lab2 --parallel
ctest --test-dir build/lab2 -C Debug --output-on-failure

```

Покрытие строк (Linux, GCC):

```bash
cd "/mnt/c/Users/Ksusha/Desktop/учеба/сем 3/ппоис/лабы"
cmake -S lab2 -B build/lab2-coverage \
  -DCMAKE_BUILD_TYPE=Debug \
  -DBUILD_TESTING=ON \
  -DENABLE_COVERAGE=ON
cmake --build build/lab2-coverage --parallel
ctest --test-dir build/lab2-coverage --output-on-failure
gcovr --root lab2 \
  --filter 'include/.*' \
  --filter 'src/.*' \
  --exclude 'tests/.*' \
  --exclude 'app/.*' \
  --print-summary \
  --fail-under-line 90
```

Последняя команда возвращает ненулевой код, если покрытие строк исходников ниже 90%. Это делает порог проверяемым условием CI, а не декларацией в документации. Для MSVC эта команда с `gcovr` не предназначена; на Windows запускаются сборка и тесты, а порог покрытия проверяется в Linux job CI.

## 6. Форматирование, статический анализ и структурная проверка

Выполнить все проверки по отдельности из корня репозитория:

```bash
# Проверить структуру ООП-модели и количественные требования
python3 lab2/tools/check_structure.py

# Привести C++-файлы к стилю проекта
find lab2/include lab2/src lab2/app lab2/tests -type f \
  \( -name '*.hpp' -o -name '*.cpp' \) -print0 | xargs -0 clang-format -i

# Проверить форматирование без изменения файлов
find lab2/include lab2/src lab2/app lab2/tests -type f \
  \( -name '*.hpp' -o -name '*.cpp' \) -print0 | xargs -0 clang-format --dry-run --Werror

# Статический анализ
cppcheck --enable=warning,performance,portability --error-exitcode=1 \
  --std=c++17 lab2/include lab2/src lab2/app lab2/tests

# Проверить пробелы и конфликтные маркеры в изменениях Git
git diff --check
```

`clang-format -i` автоматически форматирует файлы согласно `lab2/.clang-format`; `--dry-run --Werror` только проверяет и завершает работу с ошибкой при несоответствии. `cppcheck` ищет потенциальные ошибки, проблемы производительности и переносимости. `check_structure.py` проверяет 1 класс = 1 файл, совпадение имени файла с именем класса и пороги задания.

## 7. Генерация и открытие документации

Для HTML-документации необходим Doxygen. Из корня репозитория:

```bash
cd lab2
doxygen Doxyfile
```

После успешной генерации главная страница будет здесь:

```text
lab2/docs/html/index.html
```

Открыть документацию в браузере из консоли:

```bash
python3 tools/open_docs.py
```

Можно выполнить одной командой из корня репозитория:

```bash
make -C lab2 docs-open
```

Windows (PowerShell):

```powershell
cd lab2
doxygen Doxyfile
python tools/open_docs.py
```

Документация показывает структуру классов, их публичные и приватные члены, исходные файлы и навигацию по связям; текстовые назначения классов подробно приведены в таблице этого README. Для навигации по файловой структуре также используйте таблицу классов ниже.

## 8. Подробная таблица классов предметной области

Таблица сгенерирована скриптом `tools/generate_class_index.py` непосредственно из текущих заголовков C++. В ней указаны назначение класса, реальные поля, методы, прямые ассоциации и кликабельный путь к файлу. Чтобы обновить её после изменения модели:

```bash
cd lab2
python3 tools/generate_class_index.py
```

При защите можно открыть любой путь из таблицы и сопоставить фактический код с описанием. Важно объяснять не только название класса, но и его ответственность в модели, данные, которыми он владеет, и объекты, с которыми он взаимодействует.

<!-- CLASS_INDEX_START -->
### Участники, абонементы и финансы

| Класс и файл | Назначение | Поля | Методы | Прямые ассоциации / композиция |
|---|---|---|---|---|
| **Member**<br>[`include/sports_club/domain/Member.hpp`](include/sports_club/domain/Member.hpp) | Участник клуба: контактные данные, состояние учётной записи и бонусные баллы. | `id`, `name`, `email`, `active`, `loyalty_points` | `activate()`, `deactivate()`, `add_points()` | — |
| **MembershipPlan**<br>[`include/sports_club/domain/MembershipPlan.hpp`](include/sports_club/domain/MembershipPlan.hpp) | Описание тарифа: стоимость, срок действия и лимит посещений. | `name`, `monthly_price`, `duration_days`, `visit_limit` | `price_for_months()`, `permits_visits()` | — |
| **Membership**<br>[`include/sports_club/domain/Membership.hpp`](include/sports_club/domain/Membership.hpp) | Оформленный абонемент, напрямую связанный с объектом участника и тарифом. | `id`, `member`, `plan`, `start_day`, `end_day`, `visits_left`, `frozen` | `active_on()`, `consume_visit()`, `renew()`, `freeze()` | member → Member (прямая ссылка); plan → MembershipPlan (композиция) |
| **LoyaltyAccount**<br>[`include/sports_club/domain/LoyaltyAccount.hpp`](include/sports_club/domain/LoyaltyAccount.hpp) | Бонусный счёт участника; напрямую обновляет баллы связанного Member. | `owner`, `points`, `lifetime_earned` | `earn()`, `redeem()` | owner → Member (прямая ссылка) |
| **Payment**<br>[`include/sports_club/domain/Payment.hpp`](include/sports_club/domain/Payment.hpp) | Платёж с прямой ссылкой на участника-плательщика; поддерживает оплату и возврат. | `id`, `member`, `amount`, `paid`, `refunded` | `mark_paid()`, `refund()`, `is_successful()` | member → Member (прямая ссылка) |
| **Invoice**<br>[`include/sports_club/domain/Invoice.hpp`](include/sports_club/domain/Invoice.hpp) | Счёт клуба с расчётом налога и контролем оплаты. | `number`, `subtotal`, `tax_rate`, `settled` | `total()`, `settle()` | — |
| **Discount**<br>[`include/sports_club/domain/Discount.hpp`](include/sports_club/domain/Discount.hpp) | Скидка с периодом действия и расчётом итоговой цены. | `code`, `percent`, `expires_day` | `valid_on()`, `apply()` | — |
| **PromoCode**<br>[`include/sports_club/domain/PromoCode.hpp`](include/sports_club/domain/PromoCode.hpp) | Промокод с ограниченным количеством применений. | `code`, `percent`, `uses_left` | `available()`, `redeem()` | — |
| **Coupon**<br>[`include/sports_club/domain/Coupon.hpp`](include/sports_club/domain/Coupon.hpp) | Купон на скидку, использующий объект Discount. | `code`, `discount_percent`, `remaining_uses`, `discount` | `apply()`, `consume()` | discount → Discount (композиция) |
| **MembershipService**<br>[`include/sports_club/domain/MembershipService.hpp`](include/sports_club/domain/MembershipService.hpp) | Создаёт абонементы и ищет действующий абонемент конкретного участника. | `memberships`, `sequence` | `create()`, `find_active()` | memberships → Membership (композиция) |
| **PaymentService**<br>[`include/sports_club/domain/PaymentService.hpp`](include/sports_club/domain/PaymentService.hpp) | Регистрирует платежи, сохраняет ссылки на плательщиков и рассчитывает выручку. | `payments`, `sequence` | `collect()`, `revenue()` | payments → Payment (композиция) |
| **RevenueReport**<br>[`include/sports_club/domain/RevenueReport.hpp`](include/sports_club/domain/RevenueReport.hpp) | Формирует сумму и средний размер успешных платежей по прямым ссылкам на Payment. | `period_days`, `currency`, `transactions` | `total()`, `average_payment()` | transactions → Payment (прямая ссылка) |

### Тренировки, расписание и посещения

| Класс и файл | Назначение | Поля | Методы | Прямые ассоциации / композиция |
|---|---|---|---|---|
| **TrainingSession**<br>[`include/sports_club/domain/TrainingSession.hpp`](include/sports_club/domain/TrainingSession.hpp) | Тренировка с расписанием, вместимостью и ссылками на записанных участников. | `id`, `title`, `start_minute`, `duration_minutes`, `capacity`, `participants` | `is_full()`, `remaining_places()`, `enroll()`, `remove()` | participants → Member (прямая ссылка) |
| **Reservation**<br>[`include/sports_club/domain/Reservation.hpp`](include/sports_club/domain/Reservation.hpp) | Бронирование места: хранит прямые ссылки на участника и тренировку. | `id`, `member`, `session`, `state` | `confirm()`, `cancel()` | member → Member (прямая ссылка); session → TrainingSession (прямая ссылка) |
| **AttendanceRecord**<br>[`include/sports_club/domain/AttendanceRecord.hpp`](include/sports_club/domain/AttendanceRecord.hpp) | Фиксирует интервал посещения и напрямую связан с Member и TrainingSession. | `participant`, `session`, `check_in_minute`, `check_out_minute` | `finish()`, `duration()` | participant → Member (прямая ссылка); session → TrainingSession (прямая ссылка) |
| **Schedule**<br>[`include/sports_club/domain/Schedule.hpp`](include/sports_club/domain/Schedule.hpp) | Расписание, владеющее коллекцией объектов TrainingSession. | `sessions`, `day`, `max_sessions` | `add_session()`, `find_session()`, `has_conflict()` | sessions → TrainingSession (композиция) |
| **TimeSlot**<br>[`include/sports_club/domain/TimeSlot.hpp`](include/sports_club/domain/TimeSlot.hpp) | Временной интервал для проверки пересечения тренировок. | `start_minute`, `end_minute`, `day` | `valid()`, `overlaps()` | — |
| **ScheduleService**<br>[`include/sports_club/domain/ScheduleService.hpp`](include/sports_club/domain/ScheduleService.hpp) | Выполняет запись и отмену бронирований через объект Schedule. | `schedule`, `reservation_sequence`, `today` | `reserve()`, `cancel()` | schedule → Schedule (прямая ссылка) |
| **GroupClass**<br>[`include/sports_club/domain/GroupClass.hpp`](include/sports_club/domain/GroupClass.hpp) | Групповое занятие с прямыми ссылками на тренера и участников. | `title`, `coach`, `capacity`, `participants` | `enroll()`, `leave()` | coach → Coach (прямая ссылка); participants → Member (прямая ссылка) |
| **Exercise**<br>[`include/sports_club/domain/Exercise.hpp`](include/sports_club/domain/Exercise.hpp) | Упражнение с числом подходов, повторений и рабочим весом. | `name`, `sets`, `repetitions`, `weight_kg` | `volume_kg()`, `increase_weight()` | — |
| **ExerciseSet**<br>[`include/sports_club/domain/ExerciseSet.hpp`](include/sports_club/domain/ExerciseSet.hpp) | Отдельный подход с прямой ссылкой на выполняемое упражнение Exercise. | `repetitions`, `weight_kg`, `completed`, `exercise` | `volume_kg()`, `complete()` | exercise → Exercise (прямая ссылка) |
| **WorkoutPlan**<br>[`include/sports_club/domain/WorkoutPlan.hpp`](include/sports_club/domain/WorkoutPlan.hpp) | План тренировок, непосредственно ссылающийся на объекты Exercise. | `name`, `weekly_sessions`, `exercises` | `add_exercise()`, `estimated_workload()` | exercises → Exercise (прямая ссылка) |
| **TrainingGoal**<br>[`include/sports_club/domain/TrainingGoal.hpp`](include/sports_club/domain/TrainingGoal.hpp) | Цель подготовки, напрямую связанная с объектом FitnessMetric. | `metric`, `target`, `current` | `update()`, `progress_percent()` | metric → FitnessMetric (прямая ссылка) |
| **FitnessMetric**<br>[`include/sports_club/domain/FitnessMetric.hpp`](include/sports_club/domain/FitnessMetric.hpp) | Измеряемый показатель физической подготовки. | `name`, `value`, `unit` | `increase()`, `reached()` | — |
| **Waitlist**<br>[`include/sports_club/domain/Waitlist.hpp`](include/sports_club/domain/Waitlist.hpp) | Очередь ожидания, связанная с TrainingSession и объектами Member. | `session`, `waiting_members` | `join()`, `next_member()` | session → TrainingSession (прямая ссылка); waiting_members → Member (прямая ссылка) |
| **CancellationPolicy**<br>[`include/sports_club/domain/CancellationPolicy.hpp`](include/sports_club/domain/CancellationPolicy.hpp) | Правила бесплатной отмены и расчёта комиссии. | `free_cancellation_minutes`, `fee_percent` | `may_cancel()`, `fee()` | — |
| **CheckIn**<br>[`include/sports_club/domain/CheckIn.hpp`](include/sports_club/domain/CheckIn.hpp) | Факт прохода участника в клуб в определённый день и минуту. | `member`, `day`, `minute` | `within_hours()`, `same_day()` | member → Member (прямая ссылка) |

### Спортсмены и соревнования

| Класс и файл | Назначение | Поля | Методы | Прямые ассоциации / композиция |
|---|---|---|---|---|
| **Athlete**<br>[`include/sports_club/domain/Athlete.hpp`](include/sports_club/domain/Athlete.hpp) | Спортсмен, его активность и накопленный спортивный результат. | `id`, `name`, `age`, `score`, `active` | `record_result()`, `retire()` | — |
| **Coach**<br>[`include/sports_club/domain/Coach.hpp`](include/sports_club/domain/Coach.hpp) | Тренер, напрямую связанный с видом спорта Sport и назначенными Athlete. | `id`, `name`, `specialization`, `athlete_limit`, `assigned_athletes` | `specializes_in()`, `assign_athlete()`, `release_athlete()` | specialization → Sport (прямая ссылка); assigned_athletes → Athlete (прямая ссылка) |
| **Team**<br>[`include/sports_club/domain/Team.hpp`](include/sports_club/domain/Team.hpp) | Команда с прямыми ссылками на вид спорта Sport и спортсменов Athlete. | `name`, `sport`, `max_players`, `athletes` | `add_athlete()`, `remove_athlete()` | sport → Sport (прямая ссылка); athletes → Athlete (прямая ссылка) |
| **Sport**<br>[`include/sports_club/domain/Sport.hpp`](include/sports_club/domain/Sport.hpp) | Вид спорта и допустимый размер команды. | `name`, `min_players`, `max_players` | `accepts_team_size()`, `recommended_capacity()` | — |
| **Referee**<br>[`include/sports_club/domain/Referee.hpp`](include/sports_club/domain/Referee.hpp) | Судья с уровнем сертификации и статистикой матчей. | `name`, `certification_level`, `matches_officiated` | `eligible_for()`, `officiate()` | — |
| **Competition**<br>[`include/sports_club/domain/Competition.hpp`](include/sports_club/domain/Competition.hpp) | Соревнование с регистрацией участников через прямые ссылки Member. | `name`, `capacity`, `registration_open`, `participants` | `register_participant()`, `close_registration()` | participants → Member (прямая ссылка) |
| **Tournament**<br>[`include/sports_club/domain/Tournament.hpp`](include/sports_club/domain/Tournament.hpp) | Турнир, содержащий ссылки на реальные объекты Team. | `title`, `rounds`, `finished`, `teams` | `add_team()`, `finish()` | teams → Team (прямая ссылка) |
| **Score**<br>[`include/sports_club/domain/Score.hpp`](include/sports_club/domain/Score.hpp) | Счёт матча и определение исхода. | `home_points`, `away_points`, `penalties` | `award_home()`, `award_away()`, `outcome()` | — |
| **Match**<br>[`include/sports_club/domain/Match.hpp`](include/sports_club/domain/Match.hpp) | Матч с прямыми ссылками на две команды и объект Score. | `home_team`, `away_team`, `score`, `finished` | `record_result()`, `winner()` | home_team → Team (прямая ссылка); away_team → Team (прямая ссылка); score → Score (композиция) |
| **Ranking**<br>[`include/sports_club/domain/Ranking.hpp`](include/sports_club/domain/Ranking.hpp) | Рейтинг, где очки хранятся вместе с прямой ссылкой на объект Athlete. | `points` | `add_athlete()`, `add_points()`, `rank_of()` | points → Athlete (прямая ссылка) |
| **Achievement**<br>[`include/sports_club/domain/Achievement.hpp`](include/sports_club/domain/Achievement.hpp) | Достижение участника с целевым и текущим прогрессом. | `title`, `target`, `progress`, `unlocked` | `advance()`, `reset()` | — |
| **Medal**<br>[`include/sports_club/domain/Medal.hpp`](include/sports_club/domain/Medal.hpp) | Награда, напрямую привязанная к объекту Athlete. | `type`, `year`, `athlete` | `valid_year()`, `label()` | athlete → Athlete (прямая ссылка) |
| **EventRegistration**<br>[`include/sports_club/domain/EventRegistration.hpp`](include/sports_club/domain/EventRegistration.hpp) | Регистрация участника на соревнование с прямыми ссылками на Member и Competition. | `paid`, `cancelled`, `participant`, `event` | `pay()`, `cancel()` | participant → Member (прямая ссылка); event → Competition (прямая ссылка) |

### Филиалы, помещения и оборудование

| Класс и файл | Назначение | Поля | Методы | Прямые ассоциации / композиция |
|---|---|---|---|---|
| **Branch**<br>[`include/sports_club/domain/Branch.hpp`](include/sports_club/domain/Branch.hpp) | Филиал клуба, содержащий принадлежащие ему залы GymHall. | `name`, `address`, `halls` | `add_hall()`, `has_hall()` | halls → GymHall (композиция) |
| **Facility**<br>[`include/sports_club/domain/Facility.hpp`](include/sports_club/domain/Facility.hpp) | Объект клуба с вместимостью, текущей загрузкой и состоянием доступности. | `name`, `capacity`, `occupancy`, `closed` | `admit()`, `release()`, `utilization_percent()` | — |
| **GymHall**<br>[`include/sports_club/domain/GymHall.hpp`](include/sports_club/domain/GymHall.hpp) | Спортивный зал, напрямую связанный с объектом Sport, вместимостью и состоянием бронирования. | `name`, `sport`, `capacity`, `reserved` | `supports()`, `reserve()`, `release()` | sport → Sport (прямая ссылка) |
| **Locker**<br>[`include/sports_club/domain/Locker.hpp`](include/sports_club/domain/Locker.hpp) | Шкафчик, напрямую связанный с текущим владельцем Member. | `number`, `occupied`, `member` | `assign()`, `release()` | member → Member (прямая ссылка) |
| **LockerAssignment**<br>[`include/sports_club/domain/LockerAssignment.hpp`](include/sports_club/domain/LockerAssignment.hpp) | Назначение шкафчика: прямая связь Locker и Member. | `locker`, `member`, `active` | `belongs_to()`, `terminate()` | locker → Locker (прямая ссылка); member → Member (прямая ссылка) |
| **Equipment**<br>[`include/sports_club/domain/Equipment.hpp`](include/sports_club/domain/Equipment.hpp) | Единица спортивного инвентаря и учёт доступного количества. | `name`, `total_units`, `available_units` | `borrow()`, `give_back()` | — |
| **EquipmentCatalog**<br>[`include/sports_club/domain/EquipmentCatalog.hpp`](include/sports_club/domain/EquipmentCatalog.hpp) | Каталог инвентаря с прямыми ссылками на объекты Equipment. | `items`, `storage_limit` | `add()`, `available_units()` | items → Equipment (прямая ссылка) |
| **MaintenanceRecord**<br>[`include/sports_club/domain/MaintenanceRecord.hpp`](include/sports_club/domain/MaintenanceRecord.hpp) | Заявка на обслуживание с прямыми ссылками на Equipment и автора Member. | `equipment`, `description`, `opened_day`, `resolved`, `author` | `resolve()`, `overdue()` | equipment → Equipment (прямая ссылка); author → Member (прямая ссылка) |
| **Supplier**<br>[`include/sports_club/domain/Supplier.hpp`](include/sports_club/domain/Supplier.hpp) | Поставщик инвентаря и агрегированный рейтинг качества поставок. | `name`, `rating`, `deliveries` | `rate()`, `reliable()` | — |
| **PurchaseOrder**<br>[`include/sports_club/domain/PurchaseOrder.hpp`](include/sports_club/domain/PurchaseOrder.hpp) | Заказ оборудования с прямой ссылкой на Supplier. | `id`, `amount`, `approved`, `received`, `supplier` | `approve()`, `mark_received()` | supplier → Supplier (прямая ссылка) |
| **AccessCard**<br>[`include/sports_club/domain/AccessCard.hpp`](include/sports_club/domain/AccessCard.hpp) | Пропуск с прямой ссылкой на владельца Member. | `number`, `active`, `owner` | `enable()`, `disable()`, `authorizes()` | owner → Member (прямая ссылка) |
| **EntryGate**<br>[`include/sports_club/domain/EntryGate.hpp`](include/sports_club/domain/EntryGate.hpp) | Турникет, проверяющий доступ с помощью разрешённых объектов AccessCard. | `name`, `open`, `successful_passes`, `authorized_cards` | `open_gate()`, `admit()` | authorized_cards → AccessCard (прямая ссылка) |

### Персонал и обратная связь

| Класс и файл | Назначение | Поля | Методы | Прямые ассоциации / композиция |
|---|---|---|---|---|
| **Employee**<br>[`include/sports_club/domain/Employee.hpp`](include/sports_club/domain/Employee.hpp) | Сотрудник клуба, связанный с филиалом Branch. | `name`, `role`, `hourly_rate`, `hours_worked`, `branch` | `log_hours()`, `salary()` | branch → Branch (прямая ссылка) |
| **Shift**<br>[`include/sports_club/domain/Shift.hpp`](include/sports_club/domain/Shift.hpp) | Рабочая смена с прямой ссылкой на сотрудника Employee. | `start_minute`, `end_minute`, `closed`, `employee` | `duration()`, `close()` | employee → Employee (прямая ссылка) |
| **Payroll**<br>[`include/sports_club/domain/Payroll.hpp`](include/sports_club/domain/Payroll.hpp) | Начисление зарплаты с прямой ссылкой на Employee. | `gross_amount`, `tax_percent`, `paid`, `employee` | `net_amount()`, `settle()` | employee → Employee (прямая ссылка) |
| **Feedback**<br>[`include/sports_club/domain/Feedback.hpp`](include/sports_club/domain/Feedback.hpp) | Отзыв участника с прямой ссылкой на автора Member. | `rating`, `comment`, `author` | `positive()`, `revise()` | author → Member (прямая ссылка) |
| **Complaint**<br>[`include/sports_club/domain/Complaint.hpp`](include/sports_club/domain/Complaint.hpp) | Жалоба, связанная с участником, который её оставил. | `id`, `reporter`, `description`, `resolved` | `resolve()`, `needs_attention()` | reporter → Member (прямая ссылка) |
| **Notification**<br>[`include/sports_club/domain/Notification.hpp`](include/sports_club/domain/Notification.hpp) | Уведомление с прямой ссылкой на получателя Member. | `message`, `read`, `recipient` | `mark_read()`, `unseen()` | recipient → Member (прямая ссылка) |
| **AuditEntry**<br>[`include/sports_club/domain/AuditEntry.hpp`](include/sports_club/domain/AuditEntry.hpp) | Запись аудита с прямой ссылкой на Employee, выполнившего действие. | `action`, `day`, `responsible` | `describe()`, `newer_than()` | responsible → Employee (прямая ссылка) |

### Отчётность

| Класс и файл | Назначение | Поля | Методы | Прямые ассоциации / композиция |
|---|---|---|---|---|
| **CapacityReport**<br>[`include/sports_club/domain/CapacityReport.hpp`](include/sports_club/domain/CapacityReport.hpp) | Отчёт о загрузке, рассчитываемой непосредственно по объекту Facility. | `facility` | `utilization()`, `available_places()` | facility → Facility (прямая ссылка) |
| **ClubStatistics**<br>[`include/sports_club/domain/ClubStatistics.hpp`](include/sports_club/domain/ClubStatistics.hpp) | Сводные метрики и ссылки на объекты Member, попавшие в статистику. | `active_members`, `total_members`, `visits`, `member_records` | `active_member_percent()`, `visits_per_member()` | member_records → Member (прямая ссылка) |

### Фасад приложения

| Класс и файл | Назначение | Поля | Методы | Прямые ассоциации / композиция |
|---|---|---|---|---|
| **SportsClub**<br>[`include/sports_club/SportsClub.hpp`](include/sports_club/SportsClub.hpp) | Фасад приложения: связывает участников, расписание, абонементы, платежи и посещения. | `name_`, `next_member_id_`, `next_session_id_`, `current_day_`, `members_`, `schedule_`, `main_facility_`, `membership_service_`, `payment_service_`, `schedule_service_` | `SportsClub()`, `register_member()`, `deactivate_member()`, `create_session()`, `buy_membership()`, `book_session()`, `cancel_booking()`, `collect_payment()`, `check_in()`, `check_out()`, `report()`, `member_count()`, `session_count()`, `revenue()`, `members()`, `schedule()` | members_ → Member (композиция); schedule_ → Schedule (композиция); main_facility_ → Facility (композиция); membership_service_ → MembershipService (композиция); payment_service_ → PaymentService (композиция); schedule_service_ → ScheduleService (композиция) |
### Собственные исключения

| Исключение и файл | Базовый класс | Когда выбрасывается |
|---|---|---|
| **BookingNotFoundException**<br>[`include/sports_club/exceptions/BookingNotFoundException.hpp`](include/sports_club/exceptions/BookingNotFoundException.hpp) | `ClubException` | Тренировка или запись не найдена. |
| **ClassFullException**<br>[`include/sports_club/exceptions/ClassFullException.hpp`](include/sports_club/exceptions/ClassFullException.hpp) | `ClubException` | В группе или тренировке нет свободных мест. |
| **ClubException**<br>[`include/sports_club/exceptions/ClubException.hpp`](include/sports_club/exceptions/ClubException.hpp) | `std` | Общая ошибка предметной области. |
| **DuplicateMemberException**<br>[`include/sports_club/exceptions/DuplicateMemberException.hpp`](include/sports_club/exceptions/DuplicateMemberException.hpp) | `ClubException` | Повторная регистрация по e-mail. |
| **EquipmentUnavailableException**<br>[`include/sports_club/exceptions/EquipmentUnavailableException.hpp`](include/sports_club/exceptions/EquipmentUnavailableException.hpp) | `ClubException` | Нет доступного спортивного инвентаря. |
| **InsufficientBalanceException**<br>[`include/sports_club/exceptions/InsufficientBalanceException.hpp`](include/sports_club/exceptions/InsufficientBalanceException.hpp) | `ClubException` | Не хватает бонусных баллов. |
| **InvalidCredentialsException**<br>[`include/sports_club/exceptions/InvalidCredentialsException.hpp`](include/sports_club/exceptions/InvalidCredentialsException.hpp) | `ClubException` | Неверные учётные данные. |
| **MemberNotFoundException**<br>[`include/sports_club/exceptions/MemberNotFoundException.hpp`](include/sports_club/exceptions/MemberNotFoundException.hpp) | `ClubException` | Участник не найден. |
| **MembershipExpiredException**<br>[`include/sports_club/exceptions/MembershipExpiredException.hpp`](include/sports_club/exceptions/MembershipExpiredException.hpp) | `ClubException` | Абонемент истёк, заморожен или исчерпан. |
| **PaymentFailedException**<br>[`include/sports_club/exceptions/PaymentFailedException.hpp`](include/sports_club/exceptions/PaymentFailedException.hpp) | `ClubException` | Платёж некорректен или операция оплаты невозможна. |
| **ResourceUnavailableException**<br>[`include/sports_club/exceptions/ResourceUnavailableException.hpp`](include/sports_club/exceptions/ResourceUnavailableException.hpp) | `ClubException` | Зал, расписание или другой ресурс недоступен. |
| **ScheduleConflictException**<br>[`include/sports_club/exceptions/ScheduleConflictException.hpp`](include/sports_club/exceptions/ScheduleConflictException.hpp) | `ClubException` | Пересекаются временные интервалы занятий. |
| **ValidationException**<br>[`include/sports_club/exceptions/ValidationException.hpp`](include/sports_club/exceptions/ValidationException.hpp) | `ClubException` | Неверные данные или запрещённый переход состояния. |
<!-- CLASS_INDEX_END -->

## 9. Исключения

В приложении определена собственная иерархия исключений, отделяющая ошибки предметной области от низкоуровневых ошибок выполнения. `ClubException` — базовый тип; остальные 12 типов описывают конкретные нарушения правил клуба. Таблица исключений с путями к отдельным файлам формируется вместе с индексом классов в разделе 8.

Исключения используются для ошибок валидации, отсутствующих участников/записей, недоступных тренировок и оборудования, конфликтов расписания, ошибок платежа и недостатка бонусных баллов. Консольный уровень перехватывает исключения и выводит пользователю читаемое сообщение вместо аварийного завершения.

## 10. Возможности консольного приложения

После запуска `sports_club` отображается меню. Оно позволяет:

1. зарегистрировать участника и просмотреть список участников;
2. создать тренировку и посмотреть расписание;
3. оформить абонемент;
4. записать участника на тренировку и отменить бронирование;
5. принять платёж;
6. зафиксировать посещение;
7. вывести сводный отчёт клуба;
8. корректно завершить работу.

При вводе операций используются идентификаторы, показываемые CLI. Это только интерфейс выбора сущностей: внутри фасад разрешает идентификатор в объект и устанавливает прямую ссылку на него. Поэтому в предметных классах ассоциации остаются объектными.

## 11. GitHub Actions: что запускается и зачем

Workflow расположен в `.github/workflows/lab2-ci.yml` в корне репозитория. Он запускается при `push` в ветки и при Pull Request. При публикации тега формата `v*` дополнительно создаётся GitHub Release.

### Проверка качества (Ubuntu)

| Шаг Actions | Что выполняет | Зачем это нужно |
|---|---|---|
| Checkout repository | Получает исходники текущего коммита | Работать с тем кодом, который отправлен в GitHub |
| Install build and quality tools | Устанавливает CMake, GCC, clang-format, cppcheck, gcovr и Doxygen | Подготавливает инструменты сборки и проверок |
| Format C++ source files | Форматирует C++ через `.clang-format` | Единый стиль кода до анализа и сборки |
| Check patch whitespace | Запускает `git diff --check` | Ищет ошибочные пробелы и конфликтные маркеры |
| Check one-class-per-file and thresholds | Запускает `check_structure.py` | Проверяет количество элементов модели и принцип 1 класс = 1 файл |
| Static analysis with Cppcheck | Запускает `cppcheck` | Находит потенциальные дефекты до запуска |
| Configure debug and coverage build | Создаёт CMake Debug build с включённым coverage | Генерирует конфигурацию компиляции и тестов |
| Compile application and tests | Компилирует приложение и тесты | Проверяет корректность компиляции |
| Run all unit tests | Запускает `ctest` | Проверяет поведение программы автоматически |
| Enforce minimum 90 percent line coverage | Считает покрытие `gcovr` и требует не менее 90% | Контролирует критерий покрытия задания |
| Generate Doxygen HTML documentation | Запускает Doxygen | Проверяет генерацию HTML-документации |
| Upload HTML documentation artifact | Загружает `docs/html` в артефакт `lab2-api-docs` | Позволяет скачать документацию из конкретного запуска Actions |

### Сборка артефактов на трёх ОС

Отдельная matrix job выполняет Release-сборку и тесты на `ubuntu-latest`, `windows-latest` и `macos-latest`. Для Windows используется статическая версия runtime MSVC, поэтому для запуска приложения не требуется отдельно устанавливать Visual C++ Redistributable. Для каждой системы создаётся отдельный архив с исполняемым файлом и README, а затем архив публикуется через `actions/upload-artifact@v4`. Так можно скачать именно ту сборку, которая предназначена для нужной операционной системы.

### Как скачать артефакт из Actions

1. Открой репозиторий GitHub и перейди во вкладку **Actions**.
2. Выбери последний успешный запуск workflow **Lab 2 - Sports Club**.
3. В нижней части страницы найди блок **Artifacts**.
4. Скачай `sports-club-linux-x86_64`, `sports-club-windows-x86_64` или `sports-club-macos-*` в соответствии со своей системой.
5. Распакуй архив и запусти файл из консоли (см. раздел «Релизы» ниже).

Artifacts привязаны к запуску workflow и доступны для скачивания из его страницы. GitHub хранит их ограниченный срок, поэтому для долговременного распространения используется Release.

### Как создать релиз вручную

После успешного CI на ветке, из корня репозитория:

```bash
git switch main
git pull
git tag v1.0.0
git push origin v1.0.0
```

Публикация тега `v1.0.0` запускает release job. Она скачивает три платформенных архива и прикрепляет их к GitHub Release. Для следующих релизов используй новый возрастающий тег, например `v1.0.1` или `v1.1.0`.

## 12. Запуск скачанного релизного архива

### Linux

```bash
tar -xzf sports-club-linux-x86_64.tar.gz
./sports-club/bin/sports_club
```

### macOS

```bash
tar -xzf sports-club-macos-*.tar.gz
./sports-club/bin/sports_club
```

### Windows (PowerShell)

```powershell
Expand-Archive .\sports-club-windows-x86_64.zip -DestinationPath .
.\sports-club\bin\sports_club.exe
```

Архив содержит готовый исполняемый файл. Запуск выполняется из консоли, без необходимости открывать проект в IDE. Платформенный архив должен использоваться на соответствующей ОС и архитектуре.

## 13. Сборка Release локально

### Linux / macOS

```bash
cmake -S lab2 -B build/lab2-release -DCMAKE_BUILD_TYPE=Release -DBUILD_TESTING=OFF
cmake --build build/lab2-release --parallel
cmake --install build/lab2-release --prefix dist/sports-club
./dist/sports-club/bin/sports_club
```

### Windows (PowerShell)

```powershell
cmake -S lab2 -B build/lab2-release -DBUILD_TESTING=OFF
cmake --build build/lab2-release --config Release --parallel
cmake --install build/lab2-release --config Release --prefix dist/sports-club
.\dist\sports-club\bin\sports_club.exe
```

## 14. Команды через Makefile (Linux / macOS / GNU Make)

Для удобства основные операции доступны как цели Makefile. Перейти в `lab2/`:

```bash
cd lab2
```

| Команда | Действие |
|---|---|
| `make configure` | CMake-конфигурация Debug-сборки |
| `make build` | Сборка приложения и тестов |
| `make test` | Сборка и запуск CTest |
| `make run` | Сборка и запуск консольного приложения |
| `make structure` | Проверка количественных требований и 1 класс = 1 файл |
| `make coverage` | Отдельная сборка с покрытием и проверка порога 90% |
| `make format` | Автоматическое форматирование C++ |
| `make format-check` | Проверка форматирования без изменений |
| `make lint` | Статический анализ Cppcheck |
| `make docs` | Генерация HTML-документации |
| `make docs-open` | Генерация и открытие документации в браузере |
| `make verify` | Структура, статический анализ и тесты |
| `make clean` | Удаление локальных сборок и сгенерированной документации |

Путь сборки можно переопределить, например `make build BUILD_DIR=build/debug`.

## 15. Частые проблемы

- **`cmake: command not found`** — установи CMake и перезапусти терминал.
- **Не найден C++-компилятор** — на Windows открой Developer PowerShell for Visual Studio; на Linux/macOS установи GCC или Xcode Command Line Tools.
- **Нет файла `sports_club` в `build/lab2/` на Windows** — для Visual Studio используй `build/lab2/Debug/sports_club.exe` или `build/lab2/Release/sports_club.exe`.
- **`gcovr: command not found`** — установи `gcovr` (`python3 -m pip install gcovr`); проверка покрытия выполняется на GCC/Linux.
- **Windows и русские символы** — проект компилируется с `/utf-8`; для читаемого вывода в старой консоли можно перед запуском выполнить `chcp 65001`.
- **`doxygen: command not found`** — установи Doxygen; обычная сборка приложения от него не зависит.
- **`clang-format` изменил файлы** — это ожидаемо для команды `-i`; после неё проверь `git diff` и сохрани отформатированные изменения.
- **Не запускается релизный архив** — убедись, что скачан архив для твоей ОС, распакуй его полностью и запусти исполняемый файл из терминала.

## 16. Краткий чек-лист перед защитой

- [ ] `python3 lab2/tools/check_structure.py` проходит без ошибок.
- [ ] `cmake --build build/lab2 --parallel` завершается успешно.
- [ ] `ctest --test-dir build/lab2 --output-on-failure` проходит без ошибок.
- [ ] Проверка `gcovr` показывает покрытие строк не менее 90%.
- [ ] `cppcheck` и `clang-format --dry-run --Werror` не находят проблем.
- [ ] HTML-документация генерируется и открывается из консоли.
- [ ] В GitHub Actions последний запуск зелёный; понятны назначение основных job и steps.
- [ ] В Artifacts присутствуют сборки для Windows, Linux и macOS.
- [ ] GitHub Release создан по тегу и содержит платформенные исполняемые архивы.
- [ ] Можно открыть любой класс из таблицы, показать его файл, поля, методы, прямые связи и объяснить его роль.

---

**Источники требований:** [описание лабораторной №2](https://github.com/alix-zzh/ppois-course/blob/master/ru/lab2.md) · [общие требования](https://github.com/alix-zzh/ppois-course/blob/master/ru/common_requirements.md).
