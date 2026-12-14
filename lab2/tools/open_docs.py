#!/usr/bin/env python3
"""Open generated Doxygen documentation in the operating system's browser."""
from __future__ import annotations

import sys
import webbrowser
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
INDEX = ROOT / "docs" / "html" / "index.html"


def main() -> int:
    if not INDEX.is_file():
        print("Документация пока не сгенерирована.", file=sys.stderr)
        print("Сначала выполните: make docs", file=sys.stderr)
        return 1
    opened = webbrowser.open(INDEX.resolve().as_uri())
    print(f"Документация: {INDEX}")
    if not opened:
        print("Не удалось автоматически открыть браузер. Откройте этот файл вручную.", file=sys.stderr)
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
