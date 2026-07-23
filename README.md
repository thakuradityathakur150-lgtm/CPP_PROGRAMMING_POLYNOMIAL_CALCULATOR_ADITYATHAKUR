# Polynomial Calculator & Calculus Toolkit

A robust, modular, and maintainable C++17 application for educational and numeric computations involving univariate polynomials.

## Overview
This toolkit provides a high-performance `Polynomial` class alongside an interactive Command Line Interface (CLI). It supports arithmetic operations, evaluations using Horner's Method, symbolic calculus (differentiation and integration), and numerical integration (Trapezoidal and Simpson's 1/3 rules).

## Key Features & Mathematical Formulas

- **Dense Coefficient Storage**: Polynomials are stored as `std::vector<double>` where index `i` holds the coefficient of `x^i`. Trailing zeros are automatically trimmed to maintain strict degree representation.
- **Horner's Method**: Evaluation of `P(x)` is executed in $O(n)$ time using Horner's Method: 
  $$P(x) = c_0 + x(c_1 + x(c_2 + ... + x(c_n)...))$$
- **Symbolic Differentiation & Integration**: Power Rule applied strictly.
  - Derivative: $\frac{d}{dx}(cx^n) = (n \cdot c)x^{n-1}$
  - Indefinite Integral: $\int cx^n dx = \frac{c}{n+1}x^{n+1} + C$
- **Numerical Integration**:
  - **Composite Trapezoidal Rule**: Converges at $O(h^2)$. Useful for baseline definite integral approximations.
  - **Composite Simpson's 1/3 Rule**: Converges at $O(h^4)$. Highly accurate; exact for polynomials up to degree 3.
- **Interactive CLI & File Persistence**: Build polynomials interactively, operate on them, and save/load your session history seamlessly via `polynomials.txt`.

## Architecture and File Structure

```text
├── CMakeLists.txt         # CMake build configuration
├── .gitignore             # Ignores build artifacts and executables
├── include/
│   ├── Polynomial.hpp     # Polynomial class declaration and API
│   └── CLI.hpp            # Interactive CLI loop declaration
├── src/
│   ├── Polynomial.cpp     # Polynomial logic and calculus algorithms
│   ├── CLI.cpp            # CLI menu operations and file I/O
│   └── main.cpp           # Program entry point (runs the CLI)
└── tests/
    └── test_main.cpp      # Automated unit tests for math accuracy
```

## Prerequisites

- A C++17 compliant compiler (e.g., GCC 6.3+, Clang, MSVC).
- CMake 3.16+ (Optional, for building via CMake).

## Step-by-Step Compilation Instructions

### Option 1: Direct Compilation using `g++` (Recommended for MinGW/Windows)
To build the interactive CLI application:
```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 -I"include" -o "PolynomialCalc.exe" "src/Polynomial.cpp" "src/CLI.cpp" "src/main.cpp"
```
To run it:
```bash
./PolynomialCalc.exe
```

To build and run the automated test suite:
```bash
g++ -std=c++17 -Wall -Wextra -Wpedantic -O2 -I"include" -o "run_tests.exe" "src/Polynomial.cpp" "tests/test_main.cpp"
./run_tests.exe
```

### Option 2: Using CMake
```bash
mkdir build
cd build
cmake ..
cmake --build .
```
This will generate both `PolynomialCalc` and `run_tests` executables in the `build/` directory.

## Example Execution Log

```text
--- Active Polynomials ---
P1(x) = 2x^2 - 3x + 1  (degree 2)
P2(x) = x^2  (degree 2)
--------------------------

========== Polynomial Calculator ==========
1. Edit Active Polynomials (P1, P2)
2. Perform Arithmetic (P1 + P2, P1 - P2, P1 * P2)
3. Evaluate P(x) for specific x
4. Calculate Derivative & Indefinite Integral
5. Calculate Definite Integral over [a, b]
6. Save Polynomials to file
7. Load Polynomials from file
0. Exit
===========================================
Select an option: 4

[1] Calculus on P1
[2] Calculus on P2
[0] Cancel
> 1

P(x)  = 2x^2 - 3x + 1
P'(x) = 4x - 3
∫P dx = 0.666667x^3 - 1.5x^2 + x + C
```

## Contributing
Ensure that all new features are backed by test cases in `tests/test_main.cpp` and compile without warnings under `-Wall -Wextra -Wpedantic`.
