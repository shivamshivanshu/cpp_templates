# Competitive Programming Templates

Single-file C++ starter for Codeforces, AtCoder, and other online judges.
Install [Just](https://just.systems/man/en/), then run:

```sh
just reset      # Create main.cpp from templates/template.cpp
just run        # Build and run with io/input.txt
just test       # Run every .in/.out pair under io/samples/
just check      # Compile and link with GCC in submission mode
```

Use `just FORCE=1 reset` to replace an existing solution. `main.cpp` and
the scratch files under `io/` are gitignored. To work on several problems,
use separate files with `just FILE=b.cpp reset`.

## Commands

| Command | Action |
| --- | --- |
| `just` or `just build` | Fast local build with `-O0`, warnings, and debug logging |
| `just run` | Read `io/input.txt` and write `io/output.txt` |
| `just test` | Compare sample output with `diff -u` |
| `just release` | Build the optimized binary with debug logging disabled |
| `just check` | Verify a GCC submission build |
| `just reset` | Create a fresh solution |
| `just clean` | Remove the binary and debug symbols |
| `just clean-all` | Also clear the local precompiled header cache |

`just --list` shows the recipes. Pass overrides before the recipe name:

```sh
just FILE=b.cpp INPUT=io/b.txt OUTPUT=io/b-output.txt run
just FILE=b.cpp SAMPLES=io/samples/b test
just SANITIZE=1 test
just CXX=/usr/bin/clang++ build
just GCC=g++-15 check
```

`SANITIZE=1` adds debug symbols, ASan/UBSan, and standard library checks
to `build`, `run`, or `test`.

Local Clang and GCC builds reuse precompiled headers under `.cache/pch/`
when the solution starts with the template's standard includes. The first
build for a compiler and flag combination creates its cache entry. Use
`just PCH=0 test` to bypass it. Release and submission checks compile the
standalone source directly.

## Template

- Leave the test-count input commented for a single-case problem. Uncomment
  it when the first input value is the number of cases.
- `inp` reads scalars, pairs, and pre-sized nested containers. It returns
  `false` if extraction fails and stops at the first failure.
- `print` writes the values as space-separated tokens. `dbg` shows their
  structure on stderr in debug builds. For example, a vector of pairs prints
  as `1 2 3 4` and appears in the debug log as `[(1, 2), (3, 4)]`.
- `isPrime` uses trial division. `power(base, exponent, modulus)` requires a
  nonnegative exponent and positive modulus. `inv(value, modulus)` requires
  a modulus greater than one and returns an empty optional when no inverse
  exists.
- Copy the generated solution directly to the judge. For older solutions
  copied from previous templates, remove any local `freopen` calls before
  using `just test`.

## Compilers

On macOS, Just selects Homebrew LLVM when available and falls back to
`clang++`. On Linux, it defaults to `g++`. `CXX` selects the local compiler
and `GCC` selects the compiler for `just check`. The default language mode
is C++23. The template also builds with `just STD=c++20 build`.

`stdc++.h` is a compatibility header for older solutions on macOS. New
solutions include their own standard headers.
