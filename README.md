# C++ DSA Practice

Personal repository for practicing Data Structures and Algorithms (DSA) in C++.

## What's Tracked

Only source files are tracked in Git. The allowlist [`.gitignore`](.gitignore) ignores compiled executables (including extensionless binaries), object files, logs, and OS/editor temp files to avoid conflicts.

- Tracked: `.cpp`, `.cc`, `.cxx`, `.c++`, `.h`, `.hpp`, `.gitignore`, `README.md` *(plus existing `.vscode/` and `.prettierrc` config)*
- Ignored: compiled binaries, `build/`, `.o`, `.out`, `.exe`, `.DS_Store`, `nvim.log`, and other generated files

## Files

| File | Description |
| --- | --- |
| `2dArray.cpp` | Prints elements of a 2D vector |
| `2dArraySum.cpp` | Computes row-wise sums of a 2D vector |
| `ConcatenationOfArray.cpp` | Concatenates a vector with itself |
| `RichestCustomerWealth.cpp` | Finds the row (customer) with the highest total wealth |
| `div23.cpp` | Prints and counts numbers divisible by both 2 and 3 |
| `fizzBuzz.cpp` | FizzBuzz practice using `vector<string>` |
| `hello_dsa.cpp` | Two Sum using `unordered_map` (C++17) |
| `main.cpp` | Basic hello world program |
| `runningSumOf1dArray.cpp` | In-place running sum of a 1D vector |
| `threesum.cpp` | Input/output compile test (`n * 2`) |
| `typeConversion.cpp` | Converts a vector of integers to strings using `to_string` |
| `whileLoop.cpp` | Starter template for `while` loop practice |

## Compile & Run

These files use `#include <bits/stdc++.h>`, so compile with GCC:

```bash
# macOS (Homebrew GCC)
g++-16 -std=c++17 hello_dsa.cpp -o hello_dsa && ./hello_dsa

# Linux (or systems where g++ points to GCC)
g++ -std=c++17 hello_dsa.cpp -o hello_dsa && ./hello_dsa
```

## Git Workflow

Compiled binaries are ignored automatically by `.gitignore`, so you can safely add and push new `.cpp` files:

```bash
git add .
git commit -m "Add <problem> solution"
git push
```
