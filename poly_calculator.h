#ifndef POLY_CALCULATOR_H
#define POLY_CALCULATOR_H

#include <string>
#include <vector>
#include <complex>
#include <utility>

using namespace std;

// Formats a number without trailing zeros:
// 2.000000 -> "2", 0.500000 -> "0.5", -0.0000001 -> "0"
string formatNumber(double value, int precision = 6);

class Polynomial
{
private:
    struct Node
    {
        double coefficient;
        int exponent;
        Node* next;
    };

    Node* head;

    void clear();
    void insertTerm(double coefficient, int exponent);

public:
    Polynomial();
    Polynomial(const Polynomial& other);
    Polynomial& operator=(const Polynomial& other);
    ~Polynomial();

    // Input and display
    bool addTerm(double coefficient, int exponent);
    bool setExpression(const string& expression);
    bool setEquation(const string& equation);
    void display() const;
    string toString() const;
    bool isZero() const;
    int degree() const;

    // Polynomial operations
    Polynomial add(const Polynomial& other) const;
    Polynomial subtract(const Polynomial& other) const;
    Polynomial multiply(const Polynomial& other) const;
    pair<Polynomial, Polynomial> divide(const Polynomial& divisor) const;

    // Calculus and evaluation
    Polynomial derivative() const;
    Polynomial integration() const;
    double evaluate(double x) const;

    // Equation solving and factorization
    vector<complex<double>> findRoots() const;
    void solve() const;
    void factorize() const;

    // File operations
    bool saveToFile(const string& filename) const;
    bool loadFromFile(const string& filename);

    // Qt helpers
    string solveToString() const;
    string factorizeToString() const;
    vector<pair<double, int>> getTerms() const;
};

#endif