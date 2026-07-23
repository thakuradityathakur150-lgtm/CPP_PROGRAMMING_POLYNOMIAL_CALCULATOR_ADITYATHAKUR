/**
 * @file    test_main.cpp
 * @brief   Automated Unit Tests for Polynomial Calculator
 *
 * Validates:
 *  - Zero edge cases (empty coeffs, zero degree).
 *  - Horner's method accuracy vs manual math.
 *  - Calculus accuracy (symbolic & numerical).
 *
 * @standard C++17
 */

#include "Polynomial.hpp"
#include <iostream>
#include <cmath>
#include <string>

namespace {
    int g_pass = 0;
    int g_fail = 0;

    void section(const std::string& title) {
        std::cout << "\n--- " << title << " ---\n";
    }

    void check(const std::string& label, bool cond) {
        if (cond) {
            ++g_pass;
            std::cout << "[PASS] " << label << "\n";
        } else {
            ++g_fail;
            std::cout << "[FAIL] " << label << "\n";
        }
    }

    void checkClose(const std::string& label, double expected, double actual, double tol = 1e-9) {
        if (std::abs(expected - actual) <= tol) {
            ++g_pass;
            std::cout << "[PASS] " << label << "\n";
        } else {
            ++g_fail;
            std::cout << "[FAIL] " << label << " (expected: " << expected << ", got: " << actual << ")\n";
        }
    }
}

void testZeroEdgeCases() {
    section("Zero Edge Cases");
    Polynomial pEmpty{};
    check("Empty constructor has degree 0", pEmpty.degree() == 0);
    checkClose("Empty evaluates to 0 at x=5", 0.0, pEmpty.evaluate(5.0));

    Polynomial pZeroes{0.0, 0.0, 0.0};
    check("Vector of zeroes trims to degree 0", pZeroes.degree() == 0);
    
    Polynomial pMixed{0.0, 0.0, 1.0, 0.0};
    check("Trailing zeroes trimmed (degree 2)", pMixed.degree() == 2);
}

void testHornerMethod() {
    section("Horner's Method Accuracy");
    // P(x) = 1 - 2x + 3x^2 - 4x^3
    Polynomial p{1.0, -2.0, 3.0, -4.0};
    
    // x = 2
    // Manual: 1 - 4 + 12 - 32 = -23
    checkClose("Evaluate at x=2", -23.0, p.evaluate(2.0));
    
    // x = -1.5
    // Manual: 1 - 2(-1.5) + 3(2.25) - 4(-3.375) = 1 + 3 + 6.75 + 13.5 = 24.25
    checkClose("Evaluate at x=-1.5", 24.25, p.evaluate(-1.5));
}

void testCalculusAccuracy() {
    section("Calculus Accuracy");
    // P(x) = x^4 - 3x^2 + 2x
    Polynomial p{0.0, 2.0, -3.0, 0.0, 1.0};
    
    // Derivative: P'(x) = 4x^3 - 6x + 2
    Polynomial dp = p.derivative();
    check("Derivative degree is 3", dp.degree() == 3);
    // P'(2) = 32 - 12 + 2 = 22
    checkClose("P'(2) = 22", 22.0, dp.evaluate(2.0));

    // Integral: ∫P dx = 0.2x^5 - x^3 + x^2 + C
    Polynomial ip = p.indefiniteIntegral(5.0); // C=5
    check("Integral degree is 5", ip.degree() == 5);
    // ∫P dx at x=0 is 5
    checkClose("Integral at x=0 is 5", 5.0, ip.evaluate(0.0));
    // ∫P dx at x=2 is (0.2*32 - 8 + 4) + 5 = 6.4 - 8 + 4 + 5 = 7.4
    checkClose("Integral at x=2 is 7.4", 7.4, ip.evaluate(2.0));

    // Definite integral over [0, 2] of P(x)
    // Exact symbolic = 7.4 - 5 = 2.4
    double exact = 2.4;
    double trap = p.definiteIntegral(0.0, 2.0, 1000);
    double simp = p.definiteIntegralSimpson(0.0, 2.0, 1000);
    
    checkClose("Definite integral (Trapezoidal) matches exact (tol 1e-4)", exact, trap, 1e-4);
    checkClose("Definite integral (Simpson's) matches exact (tol 1e-9)", exact, simp, 1e-9);
}

int main() {
    std::cout << "Running Automated Unit Tests...\n";
    testZeroEdgeCases();
    testHornerMethod();
    testCalculusAccuracy();

    std::cout << "\nTest Summary: " << g_pass << " passed, " << g_fail << " failed.\n";
    return (g_fail == 0) ? 0 : 1;
}
