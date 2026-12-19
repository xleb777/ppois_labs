#!/usr/bin/env python3
"""Generate the README class table from the one-class-per-file headers."""
from __future__ import annotations

import re
from collections import defaultdict
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
README = ROOT / "README.md"
DOMAIN = ROOT / "include" / "sports_club" / "domain"
EXCEPTIONS = ROOT / "include" / "sports_club" / "exceptions"
FACADE = ROOT / "include" / "sports_club" / "SportsClub.hpp"
START = "<!-- CLASS_INDEX_START -->"
END = "<!-- CLASS_INDEX_END -->"

DESCRIPTIONS = {
    "Member": "Участник клуба: контактные данные, состояние учётной записи и бонусные баллы.",
    "MembershipPlan": "Описание тарифа: стоимость, срок действия и лимит посещений.",
    "Membership": "Оформленный абонемент, напрямую связанный с объектом участника и тарифом.",
    "Payment": "Платёж с прямой ссылкой на участника-плательщика; поддерживает оплату и возврат.",
    "Invoice": "Счёт клуба с расчётом налога и контролем оплаты.",
    "Discount": "Скидка с периодом действия и расчётом итоговой цены.",
    "PromoCode": "Промокод с ограниченным количеством применений.",
    "LoyaltyAccount": "Бонусный счёт участника; напрямую обновляет баллы связанного Member.",
    "Coupon": "Купон на скидку, использующий объект Discount.",
    "MembershipService": "Создаёт абонементы и ищет действующий абонемент конкретного участника.",
    "PaymentService": "Регистрирует платежи, сохраняет ссылки на плательщиков и рассчитывает выручку.",
    "RevenueReport": "Формирует сумму и средний размер успешных платежей по прямым ссылкам на Payment.",
    "AttendanceRecord": "Фиксирует интервал посещения и напрямую связан с Member и TrainingSession.",
    "TrainingSession": "Тренировка с расписанием, вместимостью и ссылками на записанных участников.",
    "Exercise": "Упражнение с числом подходов, повторений и рабочим весом.",
    "ExerciseSet": "Отдельный подход с прямой ссылкой на выполняемое упражнение Exercise.",
    "WorkoutPlan": "План тренировок, непосредственно ссылающийся на объекты Exercise.",
    "GroupClass": "Групповое занятие с прямыми ссылками на тренера и участников.",
    "Reservation": "Бронирование места: хранит прямые ссылки на участника и тренировку.",
    "TimeSlot": "Временной интервал для проверки пересечения тренировок.",
    "Schedule": "Расписание, владеющее коллекцией объектов TrainingSession.",
    "ScheduleService": "Выполняет запись и отмену бронирований через объект Schedule.",
    "TrainingGoal": "Цель подготовки, напрямую связанная с объектом FitnessMetric.",
    "FitnessMetric": "Измеряемый показатель физической подготовки.",
    "Waitlist": "Очередь ожидания, связанная с TrainingSession и объектами Member.",
    "CancellationPolicy": "Правила бесплатной отмены и расчёта комиссии.",
    "CheckIn": "Факт прохода участника в клуб в определённый день и минуту.",
    "Athlete": "Спортсмен, его активность и накопленный спортивный результат.",
    "Team": "Команда с прямыми ссылками на вид спорта Sport и спортсменов Athlete.",
    "Coach": "Тренер, напрямую связанный с видом спорта Sport и назначенными Athlete.",
    "Referee": "Судья с уровнем сертификации и статистикой матчей.",
    "Sport": "Вид спорта и допустимый размер команды.",
    "Competition": "Соревнование с регистрацией участников через прямые ссылки Member.",
    "Tournament": "Турнир, содержащий ссылки на реальные объекты Team.",
    "Score": "Счёт матча и определение исхода.",
    "Match": "Матч с прямыми ссылками на две команды и объект Score.",
    "Ranking": "Рейтинг, где очки хранятся вместе с прямой ссылкой на объект Athlete.",
    "Achievement": "Достижение участника с целевым и текущим прогрессом.",
    "Medal": "Награда, напрямую привязанная к объекту Athlete.",
    "EventRegistration": "Регистрация участника на соревнование с прямыми ссылками на Member и Competition.",
    "Facility": "Объект клуба с вместимостью, текущей загрузкой и состоянием доступности.",
    "GymHall": "Спортивный зал, напрямую связанный с объектом Sport, вместимостью и состоянием бронирования.",
    "Locker": "Шкафчик, напрямую связанный с текущим владельцем Member.",
    "LockerAssignment": "Назначение шкафчика: прямая связь Locker и Member.",
    "Equipment": "Единица спортивного инвентаря и учёт доступного количества.",
    "MaintenanceRecord": "Заявка на обслуживание с прямыми ссылками на Equipment и автора Member.",
    "Supplier": "Поставщик инвентаря и агрегированный рейтинг качества поставок.",
    "PurchaseOrder": "Заказ оборудования с прямой ссылкой на Supplier.",
    "Branch": "Филиал клуба, содержащий принадлежащие ему залы GymHall.",
    "EquipmentCatalog": "Каталог инвентаря с прямыми ссылками на объекты Equipment.",
    "AccessCard": "Пропуск с прямой ссылкой на владельца Member.",
    "EntryGate": "Турникет, проверяющий доступ с помощью разрешённых объектов AccessCard.",
    "Employee": "Сотрудник клуба, связанный с филиалом Branch.",
    "Shift": "Рабочая смена с прямой ссылкой на сотрудника Employee.",
    "Payroll": "Начисление зарплаты с прямой ссылкой на Employee.",
    "Feedback": "Отзыв участника с прямой ссылкой на автора Member.",
    "Complaint": "Жалоба, связанная с участником, который её оставил.",
    "Notification": "Уведомление с прямой ссылкой на получателя Member.",
    "AuditEntry": "Запись аудита с прямой ссылкой на Employee, выполнившего действие.",
    "CapacityReport": "Отчёт о загрузке, рассчитываемой непосредственно по объекту Facility.",
    "ClubStatistics": "Сводные метрики и ссылки на объекты Member, попавшие в статистику.",
    "SportsClub": "Фасад приложения: связывает участников, расписание, абонементы, платежи и посещения.",
}

GROUPS = [
    ("Участники, абонементы и финансы", [
        "Member", "MembershipPlan", "Membership", "LoyaltyAccount", "Payment", "Invoice",
        "Discount", "PromoCode", "Coupon", "MembershipService", "PaymentService", "RevenueReport",
    ]),
    ("Тренировки, расписание и посещения", [
        "TrainingSession", "Reservation", "AttendanceRecord", "Schedule", "TimeSlot", "ScheduleService",
        "GroupClass", "Exercise", "ExerciseSet", "WorkoutPlan", "TrainingGoal", "FitnessMetric",
        "Waitlist", "CancellationPolicy", "CheckIn",
    ]),
    ("Спортсмены и соревнования", [
        "Athlete", "Coach", "Team", "Sport", "Referee", "Competition", "Tournament", "Score",
        "Match", "Ranking", "Achievement", "Medal", "EventRegistration",
    ]),
    ("Филиалы, помещения и оборудование", [
        "Branch", "Facility", "GymHall", "Locker", "LockerAssignment", "Equipment", "EquipmentCatalog",
        "MaintenanceRecord", "Supplier", "PurchaseOrder", "AccessCard", "EntryGate",
    ]),
    ("Персонал и обратная связь", [
        "Employee", "Shift", "Payroll", "Feedback", "Complaint", "Notification", "AuditEntry",
    ]),
    ("Отчётность", ["CapacityReport", "ClubStatistics"]),
    ("Фасад приложения", ["SportsClub"]),
]


def get_definition(content: str, kind: str) -> str:
    match = re.search(rf"(?m)^(?:struct|class)\s+{re.escape(kind)}\s*\{{", content)
    if not match:
        raise ValueError(f"Не найден класс {kind}")
    begin = content.index("{", match.start())
    depth = 0
    in_string = False
    in_char = False
    escaped = False
    for pos in range(begin, len(content)):
        char = content[pos]
        if in_string:
            if escaped:
                escaped = False
            elif char == "\\":
                escaped = True
            elif char == '"':
                in_string = False
        elif in_char:
            if escaped:
                escaped = False
            elif char == "\\":
                escaped = True
            elif char == "'":
                in_char = False
        else:
            if char == '"':
                in_string = True
            elif char == "'":
                in_char = True
            elif char == "{":
                depth += 1
            elif char == "}":
                depth -= 1
                if depth == 0:
                    return content[match.start():pos + 2]
    raise ValueError(f"Незакрытое определение {kind}")


def fields_and_methods(path: Path, name: str, known_names: set[str]) -> tuple[list[str], list[str], list[str]]:
    content = path.read_text(encoding="utf-8")
    definition = get_definition(content, name)
    fields: list[str] = []
    methods: list[str] = []
    associations: list[str] = []
    for line in definition.splitlines()[1:]:
        if not line.startswith("    ") or line.startswith("        "):
            continue
        code = line.strip()
        if code in ("};", "public:", "private:", "protected:"):
            continue
        if "(" in code:
            m = re.search(r"([A-Za-z_~]\w*)\s*\(", code)
            if m:
                methods.append(m.group(1) + "()")
            continue
        if not code.endswith(";"):
            continue
        declaration = code[:-1]
        declaration = re.sub(r"\{.*\}$", "", declaration).strip()
        m = re.match(r"(.+?)\s+([A-Za-z_]\w*)$", declaration)
        if not m:
            continue
        type_name, field_name = m.groups()
        fields.append(field_name)
        linked_types = [candidate for candidate in known_names if candidate != name and re.search(rf"\b{re.escape(candidate)}\b", type_name)]
        if "*" in type_name or "&" in type_name or linked_types:
            if linked_types:
                target = ", ".join(sorted(linked_types))
                kind = "прямая ссылка" if "*" in type_name or "&" in type_name else "композиция"
                associations.append(f"{field_name} → {target} ({kind})")
            else:
                associations.append(f"{field_name} ({type_name})")
    # Preserve declaration order while avoiding repeated constructor/overload names
    # in the documentation table.
    methods = list(dict.fromkeys(methods))
    return fields, methods, associations


def render_class_table() -> str:
    files = {path.stem: path for path in DOMAIN.glob("*.hpp")}
    files["SportsClub"] = FACADE
    known_names = set(files) | {p.stem for p in EXCEPTIONS.glob("*.hpp")}
    rendered: list[str] = []
    for heading, names in GROUPS:
        rendered.append(f"### {heading}\n")
        rendered.append("| Класс и файл | Назначение | Поля | Методы | Прямые ассоциации / композиция |")
        rendered.append("|---|---|---|---|---|")
        for name in names:
            path = files[name]
            relative = path.relative_to(ROOT).as_posix()
            fields, methods, associations = fields_and_methods(path, name, known_names)
            purpose = DESCRIPTIONS.get(name, "Элемент предметной области.")
            field_text = ", ".join(f"`{item}`" for item in fields) or "—"
            method_text = ", ".join(f"`{item}`" for item in methods) or "—"
            association_text = "; ".join(associations) or "—"
            rendered.append(
                f"| **{name}**<br>[`{relative}`]({relative}) | {purpose} | {field_text} | {method_text} | {association_text} |"
            )
        rendered.append("")
    return "\n".join(rendered)


def render_exception_table() -> str:
    rendered = [
        "### Собственные исключения",
        "",
        "| Исключение и файл | Базовый класс | Когда выбрасывается |",
        "|---|---|---|",
    ]
    descriptions = {
        "ClubException": "Общая ошибка предметной области.",
        "ValidationException": "Неверные данные или запрещённый переход состояния.",
        "MemberNotFoundException": "Участник не найден.",
        "DuplicateMemberException": "Повторная регистрация по e-mail.",
        "MembershipExpiredException": "Абонемент истёк, заморожен или исчерпан.",
        "InsufficientBalanceException": "Не хватает бонусных баллов.",
        "ScheduleConflictException": "Пересекаются временные интервалы занятий.",
        "ClassFullException": "В группе или тренировке нет свободных мест.",
        "ResourceUnavailableException": "Зал, расписание или другой ресурс недоступен.",
        "PaymentFailedException": "Платёж некорректен или операция оплаты невозможна.",
        "BookingNotFoundException": "Тренировка или запись не найдена.",
        "InvalidCredentialsException": "Неверные учётные данные.",
        "EquipmentUnavailableException": "Нет доступного спортивного инвентаря.",
    }
    for path in sorted(EXCEPTIONS.glob("*.hpp")):
        name = path.stem
        content = path.read_text(encoding="utf-8")
        match = re.search(r"class\s+\w+\s*:\s*public\s+(\w+)", content)
        parent = match.group(1) if match else "—"
        relative = path.relative_to(ROOT).as_posix()
        rendered.append(f"| **{name}**<br>[`{relative}`]({relative}) | `{parent}` | {descriptions[name]} |")
    rendered.append("")
    return "\n".join(rendered)


def main() -> None:
    if not README.exists():
        raise SystemExit("Сначала создайте README.md с маркерами CLASS_INDEX_START / CLASS_INDEX_END")
    text = README.read_text(encoding="utf-8")
    if START not in text or END not in text:
        raise SystemExit("В README.md отсутствуют маркеры автоматической таблицы классов")
    content = "\n" + render_class_table() + render_exception_table()
    updated = text.split(START, 1)[0] + START + content + END + text.split(END, 1)[1]
    README.write_text(updated, encoding="utf-8")
    print("README.md: таблица классов обновлена по текущим заголовкам C++.")


if __name__ == "__main__":
    main()
