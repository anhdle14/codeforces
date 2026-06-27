# Playground

Scratch space for experiments, scratch solutions, and throwaway snippets.

**Everything here is git-ignored by default** (see `.gitignore` in this folder) -
only this README and that `.gitignore` are tracked. Drop any `.cpp`, input files,
or notes here without worrying about committing them.

The Makefile accepts a path for `p`, so you can build/run/test files here
directly:

```sh
make new  p=playground/scratch              # scaffold playground/scratch.cpp
make run  p=playground/scratch              # compile + run
make test p=playground/scratch              # uses playground/scratch.in + .out
```

Or invoke the compiler directly if you prefer:

```sh
g++-16 -std=gnu++23 -O2 -fsanitize=address,undefined playground/scratch.cpp -o /tmp/scratch && /tmp/scratch
```

If you want to keep a specific file, either move it out of `playground/` or add a
negation rule for it in `playground/.gitignore` (e.g. `!keepme.cpp`).
