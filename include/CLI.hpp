/**
 * @file    CLI.hpp
 * @brief   Command Line Interface for the Polynomial Calculator
 *
 * Provides an interactive loop for users to create polynomials, perform
 * algebraic and calculus operations, and save/load state to disk.
 *
 * @author  Software Usability Specialist
 * @version 1.0
 * @standard C++17
 */

#pragma once

#include "Polynomial.hpp"
#include <string>

/**
 * @class CLI
 * @brief Interactive command-line interface handler.
 */
class CLI {
public:
    /**
     * @brief Starts the interactive menu loop. Blocks until the user exits.
     */
    void run();

private:
    Polynomial p1;
    Polynomial p2;
    const std::string saveFile = "polynomials.txt";

    // Menu operations
    void printMenu() const;
    void showActivePolynomials() const;
    
    // Handlers for specific menu options
    void editPolynomials();
    void performArithmetic();
    void evaluatePolynomial();
    void performCalculus();
    void definiteIntegral();
    void saveToFile() const;
    void loadFromFile();

    // Input helpers
    void clearInput() const;
    double readDouble(const std::string& prompt) const;
    int readInt(const std::string& prompt) const;
    Polynomial readPolynomial(const std::string& name) const;
};
