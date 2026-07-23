/**
 * @file    Polynomial.hpp
 * @brief   Declaration of the Polynomial class for the Polynomial Calculator
 *          & Calculus Toolkit.
 *
 * Represents a univariate polynomial over the reals using a dense coefficient
 * vector. Index i of `coeffs` holds the coefficient of x^i, so:
 *
 *   P(x) = coeffs[0] + coeffs[1]*x + coeffs[2]*x^2 + ...
 *
 * @author  Lead C++ Architect
 * @version 3.0
 * @standard C++17
 */

#pragma once

#include <initializer_list>
#include <iosfwd>           // forward-declare std::ostream
#include <stdexcept>        // std::invalid_argument
#include <vector>

// ─── Portability helper ───────────────────────────────────────────────────────
// [[nodiscard]] is a C++17 attribute. Guard it so the header compiles cleanly
// on GCC 6.x (partial C++17) without emitting -Wattributes warnings, while
// still providing the annotation on fully conformant toolchains.
#if defined(__has_cpp_attribute) && __has_cpp_attribute(nodiscard)
#  define NODISCARD [[nodiscard]]
#else
#  define NODISCARD
#endif

/**
 * @class Polynomial
 * @brief Dense representation of a univariate polynomial with real coefficients.
 *
 * Internal storage: `std::vector<double> coeffs`  
 *   - coeffs[i] is the coefficient of x^i  
 *   - The vector is always kept in *trimmed* form (no trailing zeros), except
 *     for the zero polynomial which is stored as {0.0}.
 */
class Polynomial {
public:
    // -------------------------------------------------------------------------
    // Constructors
    // -------------------------------------------------------------------------

    /**
     * @brief Default constructor — creates the zero polynomial P(x) = 0.
     */
    Polynomial();

    /**
     * @brief Construct from a vector of coefficients.
     *
     * @param coefficients  Dense coefficient vector; index i → x^i coefficient.
     *                      Trailing zeros are stripped automatically.
     */
    explicit Polynomial(const std::vector<double>& coefficients);

    /**
     * @brief Construct from an initializer list, enabling the convenient syntax:
     *        @code
     *          Polynomial p({1.0, -3.0, 2.0}); // 1 - 3x + 2x²
     *        @endcode
     *
     * @param coefficients  Braced list of coefficients in ascending power order.
     */
    Polynomial(std::initializer_list<double> coefficients);

    // -------------------------------------------------------------------------
    // Utility / Inspection
    // -------------------------------------------------------------------------

    /**
     * @brief  Strip trailing zero coefficients in-place.
     *
     * After trimming, the highest-index entry of `coeffs` is always non-zero,
     * unless the polynomial is identically zero (stored as {0.0}).
     *
     * @note   Called automatically by constructors and mutating operations;
     *         exposed publicly so callers can normalise after manual edits.
     */
    void trim();

    /**
     * @brief  Return the degree of the polynomial.
     *
     * The degree is defined as the index of the leading (highest-power)
     * non-zero coefficient.  The zero polynomial has degree 0 by convention.
     *
     * @return Non-negative integer degree.
     */
    NODISCARD int degree() const;

    /**
     * @brief  Boundary-safe coefficient lookup.
     *
     * @param  power  The power whose coefficient is requested.
     * @return The coefficient of x^power, or 0.0 if `power` is out of range
     *         (negative or exceeds the current degree).
     */
    NODISCARD double getCoefficient(int power) const;

    /**
     * @brief  Evaluate the polynomial at a given x using Horner's method.
     *
     * @param  x  The point at which to evaluate.
     * @return P(x).
     */
    NODISCARD double evaluate(double x) const;

    /**
     * @brief  Return a const reference to the underlying coefficient vector.
     *
     * Useful for range-based iteration and serialisation.
     */
    NODISCARD const std::vector<double>& coefficients() const noexcept;

    // -------------------------------------------------------------------------
    // Arithmetic Operators
    // -------------------------------------------------------------------------

    /** @brief Polynomial addition. */
    NODISCARD Polynomial operator+(const Polynomial& rhs) const;

    /** @brief Polynomial subtraction. */
    NODISCARD Polynomial operator-(const Polynomial& rhs) const;

    /** @brief Polynomial multiplication. */
    NODISCARD Polynomial operator*(const Polynomial& rhs) const;

    /** @brief Scalar multiplication (P * c). */
    NODISCARD Polynomial operator*(double scalar) const;

    /** @brief Compound-assignment addition. */
    Polynomial& operator+=(const Polynomial& rhs);

    /** @brief Compound-assignment subtraction. */
    Polynomial& operator-=(const Polynomial& rhs);

    // -------------------------------------------------------------------------
    // Comparison
    // -------------------------------------------------------------------------

    /** @brief Equality — compares trimmed coefficient vectors. */
    NODISCARD bool operator==(const Polynomial& rhs) const;

    /** @brief Inequality. */
    NODISCARD bool operator!=(const Polynomial& rhs) const;

    // -------------------------------------------------------------------------
    // Calculus — Symbolic
    // -------------------------------------------------------------------------

    /**
     * @brief  Symbolic differentiation via the Power Rule.
     *
     * d/dx (c * x^n) = n*c * x^(n-1)
     *
     * The derivative of any constant polynomial (degree 0) is the zero
     * polynomial.
     *
     * @return A new Polynomial representing P'(x).
     */
    NODISCARD Polynomial derivative() const;

    /**
     * @brief  Symbolic indefinite integration via the Power Rule.
     *
     * Integral(c * x^n) dx = (c / (n+1)) * x^(n+1)
     *
     * @param  C  Integration constant (default 0.0), stored as the x^0
     *            coefficient of the returned polynomial.
     * @return A new Polynomial representing the antiderivative P(x) + C.
     */
    NODISCARD Polynomial indefiniteIntegral(double C = 0.0) const;

    // -------------------------------------------------------------------------
    // Calculus — Numerical Integration
    // -------------------------------------------------------------------------

    /**
     * @brief  Definite integral over [a, b] using the Composite Trapezoidal Rule.
     *
     * Approximation: h/2 * [f(x0) + 2*f(x1) + ... + 2*f(x_{n-1}) + f(xn)]
     * where h = (b - a) / n.
     *
     * Converges at O(h²) — suitable for moderate precision requirements.
     *
     * @param  a            Lower bound of integration.
     * @param  b            Upper bound of integration.
     * @param  subintervals Number of sub-intervals (must be >= 1).
     * @return Approximation of the definite integral.
     * @throws std::invalid_argument if subintervals < 1.
     */
    NODISCARD double definiteIntegral(double a, double b,
                                      int subintervals = 1000) const;

    /**
     * @brief  Definite integral over [a, b] using Composite Simpson's 1/3 Rule.
     *
     * Approximation: h/3 * [f(x0) + 4*f(x1) + 2*f(x2) + ... + 4*f(x_{n-1}) + f(xn)]
     * Requires n to be even; if n is odd it is incremented by 1 automatically.
     *
     * Converges at O(h⁴) — significantly more accurate than the trapezoidal
     * rule for the same number of sub-intervals.
     *
     * @param  a  Lower bound of integration.
     * @param  b  Upper bound of integration.
     * @param  n  Number of sub-intervals (must be >= 2; auto-rounded to even).
     * @return Approximation of the definite integral.
     * @throws std::invalid_argument if n < 2.
     */
    NODISCARD double definiteIntegralSimpson(double a, double b,
                                             int n = 1000) const;

    // -------------------------------------------------------------------------
    // Stream Output
    // -------------------------------------------------------------------------

    /**
     * @brief  Pretty-print the polynomial to an output stream.
     *
     * Format example: "2x^2 - 3x + 1"
     */
    friend std::ostream& operator<<(std::ostream& os, const Polynomial& p);

private:
    // -------------------------------------------------------------------------
    // Data
    // -------------------------------------------------------------------------

    /** Dense coefficient storage; coeffs[i] is the coefficient of x^i. */
    std::vector<double> coeffs;
};

/** @brief Scalar multiplication (c * P) — non-member for symmetry. */
NODISCARD Polynomial operator*(double scalar, const Polynomial& p);
