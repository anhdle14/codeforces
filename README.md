# Codeforces

My Codeforces practice and solutions, C++.

## Setup

- Compiler: **GCC 16** (`g++-16`), installed via `brew install gcc`.
  Apple's `g++` is actually clang and does **not** ship `<bits/stdc++.h>`, so we
  use real GNU GCC, which mirrors the judge's "GNU G++23" environment.
- Standard: **GNU C++23** (`-std=gnu++23`).

Check the compiler is present:

```sh
g++-16 --version
```

## Workflow

Flat layout: one `.cpp` per problem, named however you like (`A.cpp`, `1850A.cpp`, ...).

```sh
make new p=A         # create A.cpp from template.cpp
make run p=A         # compile A.cpp and run (type input, Ctrl-D to end)
make run p=A i=A.in  # compile and run with A.in piped to stdin
make test p=A        # run A.in, diff output vs expected A.out (PASS/FAIL)
make build p=A       # compile only (skips if unchanged)
make clean           # remove .bin/
make help            # list all targets
```

The problem name is passed as `p=<name>` (so files can be `A.cpp`, `1850A.cpp`, ...).
Paste a problem's sample input into `A.in` and its expected output into `A.out`,
then `make test p=A` to check correctness. Comparison ignores trailing whitespace
and blank lines, matching how the judge compares output; on a mismatch you get a
diff (expected vs got) and a non-zero exit code. Use `i=` / `o=` to point at
different input/expected files, e.g. `make test p=A i=big.in o=big.out`.

### Local build flags

Builds use warnings plus AddressSanitizer / UndefinedBehaviorSanitizer and
libstdc++ debug mode (`-D_GLIBCXX_DEBUG`). This catches out-of-bounds access,
signed overflow, and bad iterators locally - bugs that would otherwise show up as
a silent WA or RE on the judge. The `-DLOCAL` define enables `dbg(...)` in the
template (a no-op when you submit).

Override defaults via variables (work as env vars or on the command line):

```sh
make build p=A CXX=g++-15 STD=gnu++20   # different compiler / standard
make build p=A SAN=0                    # disable sanitizers (faster)
```

## Submitting

Submit the raw `.cpp` file on Codeforces using the **GNU G++23** language option.
The `dbg(...)` macro and `-DLOCAL` debug code compile to nothing without the flag,
so submitted code stays clean and fast.

## Files

- `template.cpp` - starting point (fast IO, common typedefs/macros, debug helpers).
- `Makefile` - build / run / test helper (`make help`).
- `playground/` - scratch space; contents are git-ignored (see `playground/README.md`).
- `.bin/` - compiled binaries (git-ignored).
