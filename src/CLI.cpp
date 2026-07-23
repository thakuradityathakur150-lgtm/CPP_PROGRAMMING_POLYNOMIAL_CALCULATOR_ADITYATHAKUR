/**
 * @file    CLI.cpp
 * @brief   Implementation of the interactive Command Line Interface.
 *
 * @author  Software Usability Specialist
 * @version 1.0
 * @standard C++17
 */

#include "CLI.hpp"
#include <iostream>
#include <limits>
#include <sstream>
#include <fstream>
#include <vector>

void CLI::clearInput() const {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

double CLI::readDouble(const std::string& prompt) const {
    double val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val) {
            clearInput();
            return val;
        }
        std::cout << "Invalid input. Please enter a valid number.\n";
        clearInput();
    }
}

int CLI::readInt(const std::string& prompt) const {
    int val;
    while (true) {
        std::cout << prompt;
        if (std::cin >> val) {
            clearInput();
            return val;
        }
        std::cout << "Invalid input. Please enter a valid integer.\n";
        clearInput();
    }
}

Polynomial CLI::readPolynomial(const std::string& name) const {
    std::cout << "\nEntering coefficients for " << name << "\n";
    std::cout << "Enter space-separated coefficients starting from x^0 (constant) up to highest degree.\n";
    std::cout << "Example: for 2x^2 - 3x + 1, enter: 1 -3 2\n";
    std::cout << "> ";

    std::string line;
    std::getline(std::cin, line);
    std::stringstream ss(line);
    std::vector<double> coeffs;
    double c;
    while (ss >> c) {
        coeffs.push_back(c);
    }

    if (coeffs.empty()) {
        std::cout << "No coefficients entered. Setting to 0.\n";
        return Polynomial{};
    }

    return Polynomial(coeffs);
}

void CLI::showActivePolynomials() const {
    std::cout << "\n--- Active Polynomials ---\n";
    std::cout << "P1(x) = " << p1 << "  (degree " << p1.degree() << ")\n";
    std::cout << "P2(x) = " << p2 << "  (degree " << p2.degree() << ")\n";
    std::cout << "--------------------------\n";
}

void CLI::printMenu() const {
    std::cout << "\n========== Polynomial Calculator ==========\n";
    std::cout << "1. Edit Active Polynomials (P1, P2)\n";
    std::cout << "2. Perform Arithmetic (P1 + P2, P1 - P2, P1 * P2)\n";
    std::cout << "3. Evaluate P(x) for specific x\n";
    std::cout << "4. Calculate Derivative & Indefinite Integral\n";
    std::cout << "5. Calculate Definite Integral over [a, b]\n";
    std::cout << "6. Save Polynomials to file\n";
    std::cout << "7. Load Polynomials from file\n";
    std::cout << "0. Exit\n";
    std::cout << "===========================================\n";
}

void CLI::editPolynomials() {
    std::cout << "\n[1] Edit P1\n[2] Edit P2\n[0] Cancel\n";
    int choice = readInt("> ");
    if (choice == 1) {
        p1 = readPolynomial("P1");
    } else if (choice == 2) {
        p2 = readPolynomial("P2");
    }
}

void CLI::performArithmetic() {
    std::cout << "\nArithmetic Results:\n";
    std::cout << "P1 + P2 = " << (p1 + p2) << "\n";
    std::cout << "P1 - P2 = " << (p1 - p2) << "\n";
    std::cout << "P1 * P2 = " << (p1 * p2) << "\n";
}

void CLI::evaluatePolynomial() {
    std::cout << "\n[1] Evaluate P1\n[2] Evaluate P2\n[0] Cancel\n";
    int choice = readInt("> ");
    if (choice == 1 || choice == 2) {
        double x = readDouble("Enter x: ");
        if (choice == 1) {
            std::cout << "P1(" << x << ") = " << p1.evaluate(x) << "\n";
        } else {
            std::cout << "P2(" << x << ") = " << p2.evaluate(x) << "\n";
        }
    }
}

void CLI::performCalculus() {
    std::cout << "\n[1] Calculus on P1\n[2] Calculus on P2\n[0] Cancel\n";
    int choice = readInt("> ");
    if (choice == 1 || choice == 2) {
        const Polynomial& p = (choice == 1) ? p1 : p2;
        std::cout << "\nP(x)  = " << p << "\n";
        std::cout << "P'(x) = " << p.derivative() << "\n";
        std::cout << "∫P dx = " << p.indefiniteIntegral(0.0) << " + C\n";
    }
}

void CLI::definiteIntegral() {
    std::cout << "\n[1] Definite Integral of P1\n[2] Definite Integral of P2\n[0] Cancel\n";
    int choice = readInt("> ");
    if (choice == 1 || choice == 2) {
        const Polynomial& p = (choice == 1) ? p1 : p2;
        double a = readDouble("Enter lower bound a: ");
        double b = readDouble("Enter upper bound b: ");
        
        try {
            double trap = p.definiteIntegral(a, b, 1000);
            double simp = p.definiteIntegralSimpson(a, b, 1000);
            std::cout << "\n∫ from " << a << " to " << b << " of P(x) dx\n";
            std::cout << "  Trapezoidal (n=1000): " << trap << "\n";
            std::cout << "  Simpson's   (n=1000): " << simp << "\n";
            
            Polynomial antideriv = p.indefiniteIntegral(0.0);
            double exact = antideriv.evaluate(b) - antideriv.evaluate(a);
            std::cout << "  Exact (Symbolic):     " << exact << "\n";
        } catch (const std::exception& e) {
            std::cout << "Error during integration: " << e.what() << "\n";
        }
    }
}

void CLI::saveToFile() const {
    std::ofstream out(saveFile);
    if (!out) {
        std::cout << "Error: Could not open " << saveFile << " for writing.\n";
        return;
    }

    // Save P1
    for (double c : p1.coefficients()) {
        out << c << " ";
    }
    out << "\n";

    // Save P2
    for (double c : p2.coefficients()) {
        out << c << " ";
    }
    out << "\n";

    std::cout << "Polynomials saved successfully to " << saveFile << "\n";
}

void CLI::loadFromFile() {
    std::ifstream in(saveFile);
    if (!in) {
        std::cout << "Error: Could not open " << saveFile << " for reading.\n";
        return;
    }

    std::string line1, line2;
    if (std::getline(in, line1) && std::getline(in, line2)) {
        auto parsePoly = [](const std::string& line) {
            std::stringstream ss(line);
            std::vector<double> coeffs;
            double c;
            while (ss >> c) {
                coeffs.push_back(c);
            }
            if (coeffs.empty()) return Polynomial{};
            return Polynomial(coeffs);
        };

        p1 = parsePoly(line1);
        p2 = parsePoly(line2);
        std::cout << "Polynomials loaded successfully from " << saveFile << "\n";
    } else {
        std::cout << "Error: File format is invalid or incomplete.\n";
    }
}

void CLI::run() {
    while (true) {
        showActivePolynomials();
        printMenu();
        int choice = readInt("Select an option: ");

        switch (choice) {
            case 1: editPolynomials(); break;
            case 2: performArithmetic(); break;
            case 3: evaluatePolynomial(); break;
            case 4: performCalculus(); break;
            case 5: definiteIntegral(); break;
            case 6: saveToFile(); break;
            case 7: loadFromFile(); break;
            case 0: 
                std::cout << "Exiting Polynomial Calculator...\n";
                return;
            default:
                std::cout << "Invalid option. Please try again.\n";
        }
    }
}
