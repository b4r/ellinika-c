PREFIX ?= /usr/local
DESTDIR ?=
PYTHON ?= python3
CC ?= cc
CFLAGS ?= -O2 -Wall -Wextra -Wpedantic

ifeq ($(OS),Windows_NT)
HOST_OS := windows
EXEEXT := .exe
HOST_LDFLAGS ?= -static -static-libgcc -municode
else
UNAME_S := $(shell uname -s 2>/dev/null || echo Unknown)
ifeq ($(UNAME_S),Darwin)
HOST_OS := macos
EXEEXT :=
# Apple requires third-party executables to use the system dynamic linker.
HOST_LDFLAGS ?=
else
HOST_OS := linux
EXEEXT :=
HOST_LDFLAGS ?= -static
endif
endif

BIN := build/ellinika-c$(EXEEXT)
MINGW_CC ?= x86_64-w64-mingw32-gcc
MAC_CC ?= clang
LINUX_CC ?= cc
MUSL_CC ?= musl-gcc
EXAMPLE_SOURCES := $(wildcard examples/*.c examples/*.cpp)
PROJECT_DOCS := README.md README.el.md GUIDE.md START-HERE.txt PHILOSOPHY.md LLM-CONTINUITY.md TODO.md \
                ROADMAP.md PROGRESS.md TESTING.md PLATFORM-STATUS.md \
                $(wildcard docs/maintainer/reference/*) \
                docs/maintainer/history/CHANGELOG.md \
                docs/DESIGN.md docs/SOURCES.md docs/SOURCES.el.md

.PHONY: all build resources docs test test-cpp test-literals test-translate test-drivers test-translation-examples clean install uninstall release unicode-tables \
        linux-static linux-musl windows-x86_64 macos-native portability-info platform-preflight validate-native validate-native-python vim-support editor-support \
        reproducible release-check source-archive version check-version
all: build
ifeq ($(strip $(MAKECMDGOALS)),)
	@$(PYTHON) tools/release.py summary
endif

# Literal target names are discoverable by standard Make shell completions.
.PHONY: help bump version-bump bump-patch bump-minor bump-major test-version \
        tag-preview tag install-hooks uninstall-hooks
help:
	@$(PYTHON) tools/release.py help

version:
	@$(PYTHON) tools/project_version.py

check-version tag-preview tag: export RELEASE_TAG := $(value TAG)
check-version:
	@$(PYTHON) tools/project_version.py --tag "$$RELEASE_TAG"

# Keep a parallel invocation from reading and writing the catalog concurrently.
bump_goals := $(filter bump version-bump bump-patch bump-minor bump-major,$(MAKECMDGOALS))
ifneq ($(bump_goals),)
ifneq ($(filter-out version,$(MAKECMDGOALS)),$(firstword $(bump_goals)))
$(error Run one version bump at a time, then run make test separately)
endif
endif

# Only an explicit command-line VERSION may request a catalog change.
bump version-bump bump-patch bump-minor bump-major: export NEXT_VERSION := $(if $(filter command,$(origin VERSION)),$(value VERSION))
bump version-bump:
	@$(PYTHON) tools/release.py bump --exact="$$NEXT_VERSION"
ifeq ($(origin VERSION),command line)
ifneq ($(strip $(value VERSION)),)
	@$(MAKE) resources
endif
endif

bump-patch bump-minor bump-major:
	@$(PYTHON) tools/release.py bump --part "$(@:bump-%=%)" --exact="$$NEXT_VERSION"
	@$(MAKE) resources

tag-preview tag:
	@$(PYTHON) tools/release.py $@ --tag="$$RELEASE_TAG"

install-hooks uninstall-hooks:
	@$(PYTHON) tools/release.py $@

test-version:
	@$(PYTHON) tests/release.py

resources: src/generated.inc

unicode-tables:
	$(PYTHON) tools/generate_unicode_tables.py

vim-support:
	$(PYTHON) tools/build_vim.py

editor-support:
	$(PYTHON) tools/build_vim.py
	$(PYTHON) tools/build_editors.py

src/generated.inc: tools/cpp_coverage.py tools/cpp_headers.py tools/literals.py tools/number_manual.py tools/cpp_manual.py tools/cpp_reference.py tools/cpp_vocabulary.py tools/project_version.py tools/vocabulary.py tools/localized_manual.py tools/manual_lessons.py $(wildcard docs/manual-assets/*) tools/manual_model.py docs/header-guides.json $(wildcard docs/learning-labs/*) docs/catalog.json docs/diagnostics.json docs/community.schema.json docs/community-example.json docs/community-manifest.schema.json docs/community-manifest-example.json docs/features.schema.json docs/portability.schema.json docs/platform-validation.schema.json $(wildcard platform-kit/*) tools/build.py tools/build_vim.py tools/build_editors.py tools/standard_profiles.py tools/embed.py $(EXAMPLE_SOURCES) $(PROJECT_DOCS)
	$(PYTHON) tools/embed.py

build: $(BIN)

$(BIN): src/ellinika_c.c src/translate.inc src/cpp_analysis.inc src/cpp_features.inc src/lint.inc src/diagnostics.inc src/platform_validate.inc src/community.inc src/sha256.inc src/unicode_tables.inc src/generated.inc
	mkdir -p build
	$(CC) -std=c17 $(CFLAGS) -Wno-overlength-strings -DELLINIKA_BUILD_STATIC=$(if $(filter macos,$(HOST_OS)),0,1) src/ellinika_c.c $(HOST_LDFLAGS) -o $(BIN)

# Explicit release builders. Windows can be cross-compiled from Linux/macOS with
# mingw-w64. macOS must be built on macOS because Apple SDK/system linking is used.
linux-static: src/generated.inc src/unicode_tables.inc
	mkdir -p build
	$(LINUX_CC) -std=c17 $(CFLAGS) -Wno-overlength-strings -DELLINIKA_BUILD_STATIC=1 src/ellinika_c.c -static -o build/ellinika-c-linux-$$(uname -m)

# Keep the musl binary and its link map separate from the default Linux build.
linux-musl: src/generated.inc src/unicode_tables.inc
	mkdir -p build
	$(MUSL_CC) -std=c17 $(CFLAGS) -Wno-overlength-strings -DELLINIKA_BUILD_STATIC=1 src/ellinika_c.c -static -Wl,-Map=build/ellinika-c-musl.map -o build/ellinika-c-musl

windows-x86_64: src/generated.inc src/unicode_tables.inc
	mkdir -p build
	$(MINGW_CC) -std=c17 $(CFLAGS) -Wno-overlength-strings -DELLINIKA_BUILD_STATIC=1 src/ellinika_c.c -static -static-libgcc -municode -o build/ellinika-c-windows-x86_64.exe

macos-native: src/generated.inc src/unicode_tables.inc
	mkdir -p build
	$(MAC_CC) -std=c17 $(CFLAGS) -Wno-overlength-strings -DELLINIKA_BUILD_STATIC=0 src/ellinika_c.c -o build/ellinika-c-macos-$$(uname -m)

portability-info:
	@echo "Host build: $(HOST_OS) $(BIN)"
	@echo "Linux:  fully static ELF is supported (musl is preferred for widest portability)."
	@echo "Windows: one native PE .exe via MinGW-w64/LLVM-MinGW; Windows system DLLs remain OS components."
	@echo "macOS: one Mach-O file with embedded Ελληνικά-C resources; full static system linking is not supported by Apple."

platform-preflight:
	./tests/platform-preflight.sh | tee PLATFORM-PREFLIGHT.txt

validate-native: $(BIN)
	$(BIN) platform validate --output PLATFORM-VALIDATION.json --text PLATFORM-VALIDATION.txt

validate-native-python: $(BIN)
	$(PYTHON) tests/native-validate.py $(BIN) --output PLATFORM-VALIDATION-PYTHON.json --text PLATFORM-VALIDATION-PYTHON.txt

# Demonstrate that HTML is emitted by the executable itself.
docs: $(BIN)
	rm -rf build/generated-html
	$(BIN) docs build/generated-html

test-literals: $(BIN)
	$(PYTHON) tests/numeric.py $(BIN)

.PHONY: test-cpp-features test-reference

test-cpp-features: $(BIN)
	$(PYTHON) tests/cpp-features.py $(BIN)

test-reference: $(BIN)
	$(PYTHON) tests/reference-programs.py $(BIN)

test-cpp: $(BIN) test-cpp-features test-reference
	$(PYTHON) tests/cpp-members.py $(BIN)
	$(PYTHON) tests/cpp-modules.py $(BIN)
	$(PYTHON) tests/cpp-tools.py $(BIN)
	$(PYTHON) tests/cpp.py $(BIN)

test-drivers: $(BIN)
	$(PYTHON) tests/drivers.py $(BIN)

test-translation-examples: $(BIN)
	$(PYTHON) tests/cpp-tools.py $(BIN)
	gcc -std=c23 -Wall -Wextra -Wpedantic -Werror tests/gcc-labs/check.c -lm -o build/gcc-lab-controls
	./build/gcc-lab-controls
	$(PYTHON) docs/learning-labs/test.py --compilers gcc --gcc-adapters --translate-with $(BIN) --output build/gcc-translations.json
	$(PYTHON) tests/cpp.py $(BIN) --translations

test-translate: $(BIN)
	$(PYTHON) tests/translate.py $(BIN)

test: $(BIN) test-reference
	$(PYTHON) tests/annex-k.py $(BIN)
	$(PYTHON) tests/cpp-members.py $(BIN) --optional
	$(PYTHON) tests/cpp-modules.py $(BIN)
	$(PYTHON) tests/cpp-features.py $(BIN) --optional
	$(PYTHON) tests/cpp-tools.py $(BIN)
	$(PYTHON) tests/drivers.py $(BIN)
	$(PYTHON) tests/translate.py $(BIN) --optional
	$(PYTHON) tests/version.py
	$(PYTHON) tests/release.py --optional
	$(PYTHON) tests/cpp.py $(BIN) --optional
	$(PYTHON) tests/numeric.py $(BIN)
	./tests/run.sh $(BIN)
	$(PYTHON) tests/docs-validate.py
	$(PYTHON) tests/manual-colors.py
	$(PYTHON) tests/shorthand.py
	$(PYTHON) tests/header-refresh.py
	$(PYTHON) tests/manual-lessons.py
	$(PYTHON) tests/format-diagnostics.py
	@if command -v node >/dev/null 2>&1; then node tests/offline-ui.js; else echo "SKIP  Node unavailable for offline JS tests"; fi

clean:
	rm -rf build src/generated.inc editor include man docs/site

reproducible:
	$(PYTHON) tests/reproducible-build.py --source . --output REPRODUCIBILITY.json --text REPRODUCIBILITY.txt

release-check: test reproducible validate-native validate-native-python
	@test "$$ELLINIKA_SKIP_SIGNING_TEST" != 1 || { echo "Signing checks required for release-check"; exit 1; }
	$(PYTHON) docs/learning-labs/test.py

source-archive:
	$(PYTHON) tools/package.py source ellinika-c-source.zip

install: $(BIN)
	install -d $(DESTDIR)$(PREFIX)/bin
	install -m 0755 $(BIN) $(DESTDIR)$(PREFIX)/bin/ellinika-c$(EXEEXT)
	@echo "Installed one self-contained binary: $(DESTDIR)$(PREFIX)/bin/ellinika-c$(EXEEXT)"

uninstall:
	rm -f $(DESTDIR)$(PREFIX)/bin/ellinika-c$(EXEEXT)

release: test
	mkdir -p release
	cp $(BIN) release/ellinika-c-$(HOST_OS)-$$(uname -m)$(EXEEXT)
	sha256sum release/ellinika-c-$(HOST_OS)-$$(uname -m)$(EXEEXT) > release/SHA256SUMS

# Native and compatibility results are reported separately. No adapter is installed.
.PHONY: gcc-examples gcc-native
gcc-native: $(BIN)
	$(PYTHON) docs/learning-labs/test.py --compilers gcc --shorts --require-all --output build/gcc-native.json

gcc-examples: $(BIN)
	gcc -std=c23 -Wall -Wextra -Wpedantic -Werror tests/gcc-labs/check.c -lm -o build/gcc-lab-controls
	./build/gcc-lab-controls
	$(PYTHON) docs/learning-labs/test.py --compilers gcc --shorts --gcc-adapters --output build/gcc-examples.json
