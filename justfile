set export
set script-interpreter := ["sh", "-eu"]

FILE := "main.cpp"
OUT := "a"
INPUT := "io/input.txt"
OUTPUT := "io/output.txt"
SAMPLES := "io/samples"
STD := "c++23"
FORCE := "0"
SANITIZE := "0"
PCH := "1"

template := "templates/template.cpp"
binary := absolute_path(OUT)
CXX := if os() == "macos" { ```
    if prefix=$(brew --prefix llvm 2>/dev/null) && [ -x "$prefix/bin/clang++" ]; then
        printf '%s' "$prefix/bin/clang++"
    else
        printf '%s' clang++
    fi
    ``` } else { "g++" }
GCC := if os() == "macos" { ```
    for compiler in g++-15 g++-14 g++-16 g++; do
        if command -v "$compiler"; then break; fi
    done
    ``` } else { "g++" }

# Build at -O0 with warnings and a local PCH when usable.
[script]
build:
    set --
    if [ "$SANITIZE" = 1 ]; then
        set -- -g -D_GLIBCXX_DEBUG -D_GLIBCXX_DEBUG_PEDANTIC \
            -D_LIBCPP_HARDENING_MODE=_LIBCPP_HARDENING_MODE_DEBUG \
            -fsanitize=address,undefined -fno-sanitize-recover=all -fstack-protector
    fi
    set -- "-std=$STD" -O0 -Wall -Wextra -pedantic -Wshadow -Wformat=2 -Wfloat-equal \
        -Wconversion -Wshift-overflow -Wcast-qual -Wcast-align \
        -Wno-unused-const-variable -Wno-unused-function \
        "$@" -DLOCAL_JUDGE -I.

    standard_headers() {
        awk '/^#include </ { print; next } { exit }' "$1"
    }

    if [ "$PCH" != 1 ] || [ ! -f "$FILE" ]; then
        exec "$CXX" "$@" "$FILE" -o "$binary"
    fi

    # Only preload headers that this solution would include first.
    headers=$(standard_headers "$template")
    if [ -z "$headers" ] || [ "$(standard_headers "$FILE")" != "$headers" ]; then
        exec "$CXX" "$@" "$FILE" -o "$binary"
    fi

    compiler=$(command -v "$CXX")
    version=$(LC_ALL=C "$compiler" --version)
    case "$version" in
        *clang*) pch_name=headers.pch ;;
        *"Free Software Foundation"*) pch_name=headers.hpp.gch ;;
        *) exec "$compiler" "$@" "$FILE" -o "$binary" ;;
    esac

    key=$(
        printf '%s\n' "$compiler" "$version" "$headers" "$@" \
            "${SDKROOT-}" "${MACOSX_DEPLOYMENT_TARGET-}" "${CPATH-}" "${CPLUS_INCLUDE_PATH-}" \
            "${GCC_EXEC_PREFIX-}" "${COMPILER_PATH-}" | cksum
    )
    cache=".cache/pch/${key% *}-${key#* }"
    header="$cache/headers.hpp"
    pch="$cache/$pch_name"
    mkdir -p "$cache"
    work=$(mktemp -d "$cache/.build.XXXXXX")
    trap 'rm -rf "$work"' 0

    if [ ! -f "$header" ]; then
        printf '%s\n' "$headers" > "$work/headers.hpp"
        ln "$work/headers.hpp" "$header" 2>/dev/null || test -f "$header"
    fi

    precompile() {
        "$compiler" "$@" -x c++-header "$header" -o "$work/$pch_name"
        mv -f "$work/$pch_name" "$pch"
    }

    compile() {
        if [ "$pch_name" = headers.pch ]; then
            "$compiler" "$@" -include-pch "$pch" "$FILE" -o "$binary"
        else
            "$compiler" "$@" -Werror=invalid-pch -include "$header" "$FILE" -o "$binary"
        fi
    }

    if [ ! -f "$pch" ]; then
        precompile "$@"
    fi
    if compile "$@" 2>"$work/diagnostics"; then
        cat "$work/diagnostics" >&2
    else
        status=$?
        if grep -Eq 'fatal error:.*(precompiled header|PCH file)|\[-Werror=invalid-pch\]' "$work/diagnostics"; then
            precompile "$@"
            compile "$@"
        else
            cat "$work/diagnostics" >&2
            exit "$status"
        fi
    fi

# Run with io/input.txt and write io/output.txt.
[script]
run: build
    if [ "$INPUT" = io/input.txt ] && [ ! -e "$INPUT" ]; then
        mkdir -p io
        touch "$INPUT"
    fi
    "$binary" < "$INPUT" > "$OUTPUT"
    printf 'Output written to %s\n' "$OUTPUT"

# Compare all .in/.out sample pairs.
[script]
test: build
    set -- "$SAMPLES"/*.in
    if [ ! -f "$1" ]; then
        printf 'No .in samples in %s\n' "$SAMPLES" >&2
        exit 1
    fi

    actual=$(mktemp)
    trap 'rm -f "$actual"' 0
    failed=0
    for input do
        expected=${input%.in}.out
        if [ ! -f "$expected" ]; then
            printf 'Missing expected output: %s\n' "$expected" >&2
            failed=1
        elif ! "$binary" < "$input" > "$actual"; then
            printf 'Runtime failure: %s\n' "$input" >&2
            failed=1
        elif diff -u "$expected" "$actual"; then
            printf 'PASS %s\n' "$input"
        else
            failed=1
        fi
    done
    exit "$failed"

# Build an optimized binary.
[script]
release:
    "$CXX" "-std=$STD" -O2 -DONLINE_JUDGE "$FILE" -o "$binary"

# Compile and link the submission with GCC.
[script]
check:
    if ! "$GCC" -dM -E -x c++ /dev/null | awk '
        /^#define __GNUC__ / { gcc = 1 }
        /^#define __clang__ / { clang = 1 }
        END { exit !(gcc && !clang) }
    '; then
        printf '%s is not GCC. Set GCC to a GNU g++ executable.\n' "$GCC" >&2
        exit 1
    fi

    check_dir=$(mktemp -d)
    trap 'rm -f "$check_dir/submission"; rmdir "$check_dir"' 0
    "$GCC" "-std=$STD" -O2 -DONLINE_JUDGE -Wall -Wextra "$FILE" -o "$check_dir/submission"
    printf 'GCC submission build passed.\n'

# Create a solution from the template. Set FORCE=1 to overwrite.
[script]
reset:
    if [ "$FORCE" = 1 ]; then
        cp "$template" "$FILE"
    elif [ -e "$FILE" ] || [ -L "$FILE" ]; then
        printf '%s already exists. Run just FORCE=1 reset to overwrite it.\n' "$FILE" >&2
        exit 1
    else
        (set -C; cat "$template" > "$FILE")
    fi
    printf 'Created %s from %s\n' "$FILE" "$template"

# Remove the binary and debug symbols.
[script]
clean:
    rm -f "$binary"
    rm -rf "$binary.dSYM"

# Also clear the precompiled header cache.
clean-all: clean
    rm -rf .cache/pch
    rm -f stdc++.h.pch
