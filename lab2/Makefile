.PHONY: configure build test run coverage format format-check lint structure docs docs-open verify clean

BUILD_DIR ?= build
CMAKE ?= cmake
PYTHON ?= python3

configure:
	$(CMAKE) -S . -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON

build: configure
	$(CMAKE) --build $(BUILD_DIR) --parallel

test: build
	ctest --test-dir $(BUILD_DIR) --output-on-failure

run: build
	./$(BUILD_DIR)/sports_club

structure:
	$(PYTHON) tools/check_structure.py

coverage:
	$(CMAKE) -S . -B $(BUILD_DIR)-coverage -DCMAKE_BUILD_TYPE=Debug -DBUILD_TESTING=ON -DENABLE_COVERAGE=ON
	$(CMAKE) --build $(BUILD_DIR)-coverage --parallel
	ctest --test-dir $(BUILD_DIR)-coverage --output-on-failure
	gcovr --root . --filter 'include/.*' --filter 'src/.*' --exclude 'tests/.*' --exclude 'app/.*' --print-summary --fail-under-line 90

format:
	find include src app tests -type f \( -name '*.hpp' -o -name '*.cpp' \) -print0 | xargs -0 clang-format -i

format-check:
	find include src app tests -type f \( -name '*.hpp' -o -name '*.cpp' \) -print0 | xargs -0 clang-format --dry-run --Werror

lint:
	cppcheck --enable=warning,performance,portability --error-exitcode=1 --std=c++17 -Iinclude include src app tests

docs:
	doxygen Doxyfile

# Open the generated HTML landing page in the default browser.
docs-open: docs
	$(PYTHON) tools/open_docs.py

verify: structure lint test

clean:
	rm -rf $(BUILD_DIR) $(BUILD_DIR)-coverage docs/html
