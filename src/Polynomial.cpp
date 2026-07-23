/**
 * @file    Polynomial.cpp
 * @brief   Implementation of the Polynomial class.
 *
 * See include/Polynomial.hpp for full API documentation.
 *
 * @author  Lead C++ Architect
 * @version 3.0  — calculus toolkit: derivative, integral, numerical integration
 * @standard C++17
 */

#include "Polynomial.hpp"

#include <algorithm>    // std::max
#include <cmath>        // std::abs
#include <iomanip>      // std::fixed, std::setprecision
#include <ostream>
#include <sstream>
#include <stdexcept>

// ─────────────────────────────────────────────────────────────────────────────
// Anonymous namespace — file-local helpers
// ─────────────────────────────────────────────────────────────────────────────
namespace {

/// Tolerance for floating-point equality comparisons (operator==).
/// Set to 1e-9: tight enough to distinguish mathematically distinct
/// polynomials while absorbing typical double arithmetic rounding drift.
constexpr double EPSILON = 1e-9;

/// Tolerance used only for trim() — a much tighter 1e-14 so we don't
/// accidentally strip a legitimately small-but-nonzero leading coefficient
/// that was the result of a subtraction.
constexpr double TRIM_EPS = 1e-14;

/// Returns true if |x| < EPSILON (equality test).
inline bool nearZero(double x) noexcept {
    return std::abs(x) < EPSILON;
}

/// Returns true if |x| < TRIM_EPS (trim test).
inline bool nearZeroTrim(double x) noexcept {
    return std::abs(x) < TRIM_EPS;
}

} // anonymous namespace

// ─────────────────────────────────────────────────────────────────────────────
// Constructors
// ─────────────────────────────────────────────────────────────────────────────

Polynomial::Polynomial()
    : coeffs{0.0}
{}

Polynomial::Polynomial(const std::vector<double>& coefficients)
    : coeffs(coefficients)
{
    if (coeffs.empty()) {
        coeffs.push_back(0.0);  // Maintain the invariant: never empty
    }
    trim();
}

Polynomial::Polynomial(std::initializer_list<double> coefficients)
    : coeffs(coefficients)
{
    if (coeffs.empty()) {
        coeffs.push_back(0.0);
    }
    trim();
}

// ─────────────────────────────────────────────────────────────────────────────
// Utility / Inspection
// ─────────────────────────────────────────────────────────────────────────────

void Polynomial::trim() {
    // Remove trailing (highest-degree) near-zero coefficients.
    // Uses a tighter TRIM_EPS so tiny-but-nonzero leading coefficients
    // produced by subtraction are preserved.
    while (coeffs.size() > 1 && nearZeroTrim(coeffs.back())) {
        coeffs.pop_back();
    }
}

int Polynomial::degree() const {
    // coeffs is always trimmed, so the last element is the leading coefficient
    // (unless the polynomial is zero, in which case size == 1 and degree == 0).
    return static_cast<int>(coeffs.size()) - 1;
}

double Polynomial::getCoefficient(int power) const {
    if (power < 0 || power >= static_cast<int>(coeffs.size())) {
        return 0.0;     // Boundary-safe: out-of-range powers → coefficient 0
    }
    return coeffs[static_cast<std::size_t>(power)];
}

double Polynomial::evaluate(double x) const {
    // Horner's method: O(n) with minimal floating-point error.
    // P(x) = c0 + x*(c1 + x*(c2 + ... + x*cn))
    double result = 0.0;
    for (int i = degree(); i >= 0; --i) {
        result = result * x + coeffs[static_cast<std::size_t>(i)];
    }
    return result;
}

const std::vector<double>& Polynomial::coefficients() const noexcept {
    return coeffs;
}

// ─────────────────────────────────────────────────────────────────────────────
// Arithmetic Operators
// ─────────────────────────────────────────────────────────────────────────────

Polynomial Polynomial::operator+(const Polynomial& rhs) const {
    const std::size_t maxSize =
        std::max(coeffs.size(), rhs.coeffs.size());

    std::vector<double> result(maxSize, 0.0);

    for (std::size_t i = 0; i < coeffs.size(); ++i) {
        result[i] += coeffs[i];
    }
    for (std::size_t i = 0; i < rhs.coeffs.size(); ++i) {
        result[i] += rhs.coeffs[i];
    }

    return Polynomial(result);   // Constructor calls trim()
}

Polynomial Polynomial::operator-(const Polynomial& rhs) const {
    const std::size_t maxSize =
        std::max(coeffs.size(), rhs.coeffs.size());

    std::vector<double> result(maxSize, 0.0);

    for (std::size_t i = 0; i < coeffs.size(); ++i) {
        result[i] += coeffs[i];
    }
    for (std::size_t i = 0; i < rhs.coeffs.size(); ++i) {
        result[i] -= rhs.coeffs[i];
    }

    return Polynomial(result);
}

Polynomial Polynomial::operator*(const Polynomial& rhs) const {
    const std::size_t resultSize = coeffs.size() + rhs.coeffs.size() - 1;
    std::vector<double> result(resultSize, 0.0);

    for (std::size_t i = 0; i < coeffs.size(); ++i) {
        for (std::size_t j = 0; j < rhs.coeffs.size(); ++j) {
            result[i + j] += coeffs[i] * rhs.coeffs[j];
        }
    }

    return Polynomial(result);
}

Polynomial Polynomial::operator*(double scalar) const {
    std::vector<double> result(coeffs);
    for (double& c : result) {
        c *= scalar;
    }
    return Polynomial(result);
}

Polynomial& Polynomial::operator+=(const Polynomial& rhs) {
    *this = *this + rhs;
    return *this;
}

Polynomial& Polynomial::operator-=(const Polynomial& rhs) {
    *this = *this - rhs;
    return *this;
}

// ─────────────────────────────────────────────────────────────────────────────
// Comparison
// ─────────────────────────────────────────────────────────────────────────────

bool Polynomial::operator==(const Polynomial& rhs) const {
    if (coeffs.size() != rhs.coeffs.size()) {
        return false;
    }
    for (std::size_t i = 0; i < coeffs.size(); ++i) {
        if (!nearZero(coeffs[i] - rhs.coeffs[i])) {
            return false;
        }
    }
    return true;
}

bool Polynomial::operator!=(const Polynomial& rhs) const {
    return !(*this == rhs);
}

// ─────────────────────────────────────────────────────────────────────────────
// Calculus — Symbolic
// ─────────────────────────────────────────────────────────────────────────────

Polynomial Polynomial::derivative() const {
    // Derivative of a constant (degree 0) is the zero polynomial.
    if (degree() == 0) {
        return Polynomial{};
    }

    // Power Rule: d/dx(c_i * x^i) = i * c_i * x^(i-1)
    // The result has (degree) coefficients: indices 0 .. degree-1.
    const std::size_t n = coeffs.size();
    std::vector<double> result(n - 1);

    for (std::size_t i = 1; i < n; ++i) {
        // New coefficient at position (i-1) is i * c_i
        result[i - 1] = static_cast<double>(i) * coeffs[i];
    }

    return Polynomial(result);   // Constructor calls trim()
}

Polynomial Polynomial::indefiniteIntegral(double C) const {
    // Power Rule: integral(c_i * x^i) dx = (c_i / (i+1)) * x^(i+1)
    // The result has (degree + 2) coefficients: x^0 stores C, x^(i+1) gets c_i/(i+1).
    const std::size_t n = coeffs.size();
    std::vector<double> result(n + 1, 0.0);

    result[0] = C;  // Integration constant at the x^0 position

    for (std::size_t i = 0; i < n; ++i) {
        // New coefficient at position (i+1) is c_i / (i+1)
        result[i + 1] = coeffs[i] / static_cast<double>(i + 1);
    }

    return Polynomial(result);
}

// ─────────────────────────────────────────────────────────────────────────────
// Calculus — Numerical Integration
// ─────────────────────────────────────────────────────────────────────────────

double Polynomial::definiteIntegral(double a, double b, int subintervals) const {
    if (subintervals < 1) {
        throw std::invalid_argument(
            "definiteIntegral: subintervals must be >= 1");
    }

    // Composite Trapezoidal Rule:
    //   I ≈ (h/2) * [f(a) + 2*f(x_1) + ... + 2*f(x_{n-1}) + f(b)]
    //   where h = (b - a) / n
    const double h   = (b - a) / static_cast<double>(subintervals);
    double       sum = evaluate(a) + evaluate(b);   // endpoint contributions

    for (int k = 1; k < subintervals; ++k) {
        sum += 2.0 * evaluate(a + static_cast<double>(k) * h);
    }

    return (h / 2.0) * sum;
}

double Polynomial::definiteIntegralSimpson(double a, double b, int n) const {
    if (n < 2) {
        throw std::invalid_argument(
            "definiteIntegralSimpson: n must be >= 2");
    }

    // Simpson's 1/3 rule requires an even number of sub-intervals.
    if (n % 2 != 0) {
        ++n;   // silently bump to the next even number
    }

    // Composite Simpson's Rule:
    //   I ≈ (h/3) * [f(x_0) + 4*f(x_1) + 2*f(x_2) + 4*f(x_3) + ... + f(x_n)]
    //   where h = (b - a) / n
    const double h   = (b - a) / static_cast<double>(n);
    double       sum = evaluate(a) + evaluate(b);   // endpoints: coefficient 1

    for (int k = 1; k < n; ++k) {
        const double xk     = a + static_cast<double>(k) * h;
        const double weight = (k % 2 == 0) ? 2.0 : 4.0;   // alternating 4, 2
        sum += weight * evaluate(xk);
    }

    return (h / 3.0) * sum;
}

// ─────────────────────────────────────────────────────────────────────────────
// Stream Output
// ─────────────────────────────────────────────────────────────────────────────

// Helper: write a double without trailing zeros when it is a whole number.
static void writeDouble(std::ostream& os, double v) {
    const double rounded = std::round(v);
    if (std::abs(v - rounded) < 1e-9) {
        // Print as integer (no decimal point)
        os << static_cast<long long>(rounded);
    } else {
        // Print with full precision; strip trailing zeros via stringstream
        std::ostringstream oss;
        oss << v;
        os << oss.str();
    }
}

std::ostream& operator<<(std::ostream& os, const Polynomial& p) {
    const int deg = p.degree();

    // ─ Zero polynomial ──────────────────────────────────────────────────────────
    if (deg == 0 && nearZero(p.coeffs[0])) {
        return os << "0";
    }

    bool firstTerm = true;

    // Iterate from highest power down to x^0 (constant term)
    for (int i = deg; i >= 0; --i) {
        const double coeff = p.coeffs[static_cast<std::size_t>(i)];

        if (nearZero(coeff)) {
            continue;   // Skip zero-coefficient terms entirely
        }

        const double absCoeff = std::abs(coeff);
        const bool   isNeg    = (coeff < 0.0);

        // ─ Sign / separator ───────────────────────────────────────────────────
        if (!firstTerm) {
            // Insert " + " or " - " between terms
            os << (isNeg ? " - " : " + ");
        } else if (isNeg) {
            // Leading negative: print unary minus with no space
            os << "-";
        }
        firstTerm = false;

        // ─ Coefficient ──────────────────────────────────────────────────────────────
        // Suppress printing the coefficient when it is exactly ±1 AND there
        // is a variable part to follow (e.g. "x" not "1x", "-x" not "-1x").
        const bool suppressOne = (i > 0 && std::abs(absCoeff - 1.0) < 1e-9);

        if (!suppressOne) {
            writeDouble(os, absCoeff);
        }

        // ─ Variable / exponent ────────────────────────────────────────────────────
        if (i == 1) {
            os << "x";
        } else if (i > 1) {
            os << "x^" << i;
        }
        // i == 0: pure constant — nothing to append
    }

    return os;
}

// Non-member scalar multiplication (c * P)
Polynomial operator*(double scalar, const Polynomial& p) {
    return p * scalar;
}
