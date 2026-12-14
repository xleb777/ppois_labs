#!/usr/bin/env python3
"""Check the assignment's structural and quantitative requirements."""
from __future__ import annotations

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
INCLUDE = ROOT / "include" / "sports_club"
DOMAIN = INCLUDE / "domain"
EXCEPTIONS = INCLUDE / "exceptions"
FACADE = INCLUDE / "SportsClub.hpp"

CLASS_DECLARATION = re.compile(r"(?m)^(?:struct|class)\s+(\w+)")
FIELD_DECLARATION = re.compile(r"^    (?P<declaration>[^/].*;)$")
METHOD_DECLARATION = re.compile(r"^    (?:explicit\s+)?[^/].*\([^;]*\)\s*(?:const\s*)?(?:noexcept\s*)?\{")


def class_count(path: Path) -> tuple[list[str], str]:
    content = path.read_text(encoding="utf-8")
    names = CLASS_DECLARATION.findall(content)
    return names, content


def inspect_class_file(path: Path) -> tuple[int, int, int, str | None]:
    names, content = class_count(path)
    if len(names) != 1:
        return 0, 0, 0, f"{path.relative_to(ROOT)}: ожидается ровно один класс, найдено {len(names)}"
    if path.stem != names[0]:
        return 0, 0, 0, f"{path.relative_to(ROOT)}: имя файла должно совпадать с именем класса {names[0]}"

    fields = 0
    methods = 0
    associations = 0
    in_body = False
    for line in content.splitlines():
        if line.startswith(("struct ", "class ")) and "{" in line:
            in_body = True
            continue
        if not in_body:
            continue
        if line == "};":
            in_body = False
            continue
        if not line.startswith("    ") or line.startswith("        "):
            continue
        declaration = line.strip()
        if "(" in declaration:
            if METHOD_DECLARATION.match(line):
                methods += 1
            continue
        if declaration.endswith(";") and not declaration.startswith(("public:", "private:", "protected:")):
            fields += 1
            # IDs may identify an entity itself, but must not be used as a substitute
            # for an association to another domain object.
            field_match = re.search(r"([A-Za-z_]\w*)\s*(?:\{[^{}]*\})?$", declaration[:-1].strip())
            if field_match and field_match.group(1).endswith("_id"):
                problems = f"{path.relative_to(ROOT)}: поле {field_match.group(1)} похоже на внешний ключ; используйте прямую ссылку на объект"
                return fields, methods, associations, problems
            # Associations are explicit object references/pointers, including pointers
            # inside standard containers. Numeric identifiers are not counted.
            if "*" in declaration or re.search(r"\b[A-Za-z_]\w*\s*&\s*\w+", declaration):
                associations += 1
    return fields, methods, associations, None


def main() -> int:
    domain_files = sorted(DOMAIN.glob("*.hpp"))
    exception_files = sorted(EXCEPTIONS.glob("*.hpp"))
    class_files = domain_files + exception_files + [FACADE]

    problems: list[str] = []
    totals = {"fields": 0, "methods": 0, "associations": 0}
    for path in class_files:
        fields, methods, associations, error = inspect_class_file(path)
        if error:
            problems.append(error)
            continue
        totals["fields"] += fields
        totals["methods"] += methods
        totals["associations"] += associations

    # Every user-defined class/struct in the project must live in its own header.
    allowed_class_files = {path.resolve() for path in class_files}
    source_files = list(INCLUDE.rglob("*.hpp")) + list((ROOT / "src").rglob("*.cpp")) + list((ROOT / "app").rglob("*.cpp")) + list((ROOT / "tests").rglob("*.cpp"))
    for path in source_files:
        declarations, _ = class_count(path)
        if declarations and path.resolve() not in allowed_class_files:
            problems.append(f"{path.relative_to(ROOT)}: объявления пользовательских классов должны находиться каждый в отдельном файле")

    declared_classes = len(class_files)
    custom_exceptions = len(exception_files) - 1  # ClubException is the common base.
    for path in exception_files:
        if path.stem == "ClubException":
            continue
        content = path.read_text(encoding="utf-8")
        if not re.search(rf"class\s+{re.escape(path.stem)}\s*:\s*public\s+ClubException", content):
            problems.append(f"{path.relative_to(ROOT)}: исключение должно наследоваться от ClubException")
    thresholds = {
        "classes": (declared_classes, 50),
        "fields": (totals["fields"], 150),
        "methods": (totals["methods"], 100),
        "direct associations": (totals["associations"], 30),
        "derived custom exceptions": (custom_exceptions, 12),
    }

    print("Проверка структуры лабораторной №2")
    print("-----------------------------------")
    for label, (actual, required) in thresholds.items():
        status = "OK" if actual >= required else "FAIL"
        print(f"{status:4} {label:28} {actual:4} / минимум {required}")
        if actual < required:
            problems.append(f"Недостаточно: {label}: {actual}, требуется {required}")

    if problems:
        print("\nОшибки:")
        for problem in problems:
            print(f"- {problem}")
        return 1

    print(f"\nOK: {len(domain_files)} классов предметной области, "
          f"{len(exception_files)} классов исключений, 1 фасад.")
    print("OK: в каждом классовом файле объявлен ровно один класс.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
