# Codeforces practice. Run `make help` for usage.
#
# This is hand-written tooling (not CMake-generated), so it IS tracked in git.

# CXX is a built-in Make variable (default `c++` = clang on macOS, which lacks
# <bits/stdc++.h>). `?=` would NOT override a built-in default, so guard on origin:
# replace only the built-in default, while honoring env / command-line overrides.
ifeq ($(origin CXX),default)
CXX := g++-16
endif
STD ?= gnu++23
SAN ?= 1
BIN := .bin

BASE_FLAGS := -std=$(STD) -O2 -g -Wall -Wextra -Wshadow -Wconversion -DLOCAL
SAN_FLAGS  := -fsanitize=address,undefined -fno-sanitize-recover=all \
              -D_GLIBCXX_DEBUG -D_GLIBCXX_DEBUG_PEDANTIC

CXXFLAGS := $(BASE_FLAGS)
ifeq ($(SAN),1)
CXXFLAGS += $(SAN_FLAGS)
endif

# Process substitution (used by `test`) needs bash, not /bin/sh.
SHELL := /bin/bash

.DEFAULT_GOAL := help
.PHONY: help new build run test clean

# Parse-time guards: problem targets need p=<name>; build/run/test also need the
# source to exist. Firing here (not inside recipes) gives clean messages and
# avoids ugly "No rule to make target" errors from the pattern rule.
PROBLEM_GOALS := new build run test
ifneq ($(filter $(PROBLEM_GOALS),$(MAKECMDGOALS)),)
  ifeq ($(strip $(p)),)
    $(error missing p=<name>, e.g. `make $(firstword $(filter $(PROBLEM_GOALS),$(MAKECMDGOALS))) p=A`)
  endif
endif
ifneq ($(filter build run test,$(MAKECMDGOALS)),)
  ifeq ($(wildcard $(p).cpp),)
    $(error $(p).cpp not found - create it with `make new p=$(p)`)
  endif
endif

help:
	@printf '%s\n' \
	  'Codeforces practice - make targets:' \
	  '' \
	  '  make new  p=A             scaffold A.cpp from template.cpp' \
	  '  make build p=A            compile A.cpp -> $(BIN)/A (only if changed)' \
	  '  make run  p=A             compile + run (stdin from keyboard)' \
	  '  make run  p=A i=A.in      compile + run with A.in piped to stdin' \
	  '  make test p=A             run A.in, diff output vs A.out (PASS/FAIL)' \
	  '  make test p=A i=in o=out  test with explicit input/expected files' \
	  '  make clean                remove $(BIN)/' \
	  '  make help                 show this help' \
	  '' \
	  'p may be a path, so files in subfolders work too:' \
	  '  make run p=playground/scratch       # builds playground/scratch.cpp' \
	  '  make test p=contests/1850/A         # uses contests/1850/A.in + .out' \
	  '' \
	  'Environment overrides:' \
	  '  CXX   compiler        (default: g++-16)' \
	  '  STD   C++ standard    (default: gnu++23)' \
	  '  SAN   sanitizers 1/0  (default: 1; SAN=0 disables ASan/UBSan/debug mode)' \
	  '' \
	  'Local builds use GNU C++23 with warnings + ASan/UBSan + libstdc++ debug' \
	  'mode, matching the "GNU G++23" judge while catching UB before you submit.'

new:
	@test -f template.cpp || { echo "error: template.cpp not found" >&2; exit 1; }
	@dst="$(p).cpp"; \
	 test ! -e "$$dst" || { echo "error: $$dst already exists" >&2; exit 1; }; \
	 mkdir -p "$$(dirname "$$dst")"; \
	 cp template.cpp "$$dst"; echo "created $$dst"

# Incremental compile: rebuild only when the source is newer than the binary.
# `%` matches slashes too, so p can be a path like `playground/scratch` or
# `contests/1850/A`; `mkdir -p $(@D)` creates the matching dir under .bin/.
$(BIN)/%: %.cpp
	@mkdir -p $(@D)
	$(CXX) $(CXXFLAGS) $< -o $@

# `build` just ensures the binary exists/up-to-date via the pattern-rule
# prerequisite; the @: no-op recipe keeps make from printing "Nothing to be done".
build: $(BIN)/$(p)
	@:

run: $(BIN)/$(p)
	@if [ -n "$(i)" ]; then \
	   test -f "$(i)" || { echo "error: input '$(i)' not found" >&2; exit 1; }; \
	   "$(BIN)/$(p)" < "$(i)"; \
	 else \
	   "$(BIN)/$(p)"; \
	 fi

test: $(BIN)/$(p)
	@in="$(if $(i),$(i),$(p).in)"; out="$(if $(o),$(o),$(p).out)"; \
	 test -f "$$in"  || { echo "error: input '$$in' not found" >&2; exit 1; }; \
	 test -f "$$out" || { echo "error: expected '$$out' not found" >&2; exit 1; }; \
	 act="$(BIN)/$(p).actual"; \
	 "$(BIN)/$(p)" < "$$in" > "$$act" || true; \
	 norm() { awk '{ sub(/[ \t\r]+$$/, ""); a[NR]=$$0 } END { n=NR; while(n>0 && a[n]=="") n--; for(k=1;k<=n;k++) print a[k] }' "$$1"; }; \
	 if diff -q <(norm "$$act") <(norm "$$out") >/dev/null; then \
	   echo "PASS  ($(p))"; \
	 else \
	   echo "FAIL  ($(p))"; \
	   echo "--- expected ($$out)        +++ got"; \
	   diff <(norm "$$out") <(norm "$$act") | sed 's/^/  /' || true; \
	   exit 1; \
	 fi

clean:
	@rm -rf $(BIN)
	@echo "removed $(BIN)/"
