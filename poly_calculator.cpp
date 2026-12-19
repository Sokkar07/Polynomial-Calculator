#include "poly_calculator.h"

#include <iostream>
#include <iomanip>
#include <sstream>
#include <fstream>
#include <cmath>
#include <cstdlib>
#include <algorithm>
#include <stdexcept>

using namespace std;

const double EPS = 1e-9;

// ================= FORMATTING =================

string formatNumber(double value, int precision)
{
    if (fabs(value) < 0.5 * pow(10.0, -precision)) return "0";

    ostringstream out;
    out << fixed << setprecision(precision) << value;
    string t = out.str();

    if (t.find('.') != string::npos)
    {
        t.erase(t.find_last_not_of('0') + 1);
        if (t.back() == '.') t.pop_back();
    }

    return t == "-0" ? "0" : t;
}

static string formatComplex(const complex<double>& z)
{
    string re = formatNumber(z.real()), im = formatNumber(fabs(z.imag()));
    if (im == "0") return re;

    string part = (im == "1") ? "i" : im + "i", sign = z.imag() < 0 ? "-" : "";
    if (re == "0") return sign + part;

    return re + (sign.empty() ? " + " : " - ") + part;
}

static string factorString(const complex<double>& r)
{
    string re = formatNumber(r.real());

    if (formatNumber(fabs(r.imag())) != "0") return "(x - (" + formatComplex(r) + "))";
    if (re == "0") return "x";

    return r.real() > 0 ? "(x - " + re + ")" : "(x + " + re.substr(1) + ")";
}

// ================= LIST MANAGEMENT =================

Polynomial::Polynomial() : head(nullptr) {}

Polynomial::Polynomial(const Polynomial& other) : head(nullptr) { *this = other; }

Polynomial::~Polynomial() { clear(); }

Polynomial& Polynomial::operator=(const Polynomial& other)
{
    if (this != &other)
    {
        clear();
        for (Node* p = other.head; p; p = p->next)
            insertTerm(p->coefficient, p->exponent);
    }
    return *this;
}

void Polynomial::clear()
{
    while (head)
    {
        Node* temp = head;
        head = head->next;
        delete temp;
    }
}

// Inserts a term, keeping the list sorted by exponent (descending)
void Polynomial::insertTerm(double coefficient, int exponent)
{
    if (fabs(coefficient) < EPS) return;

    Node** link = &head;
    while (*link && (*link)->exponent > exponent)
        link = &(*link)->next;

    // Same exponent: combine, and remove the node if it becomes zero
    if (*link && (*link)->exponent == exponent)
    {
        (*link)->coefficient += coefficient;

        if (fabs((*link)->coefficient) < EPS)
        {
            Node* dead = *link;
            *link = dead->next;
            delete dead;
        }
        return;
    }

    *link = new Node{ coefficient, exponent, *link };
}

bool Polynomial::addTerm(double coefficient, int exponent)
{
    if (exponent < 0) return false;

    insertTerm(coefficient, exponent);
    return true;
}

// ================= PARSING =================

bool Polynomial::setExpression(const string& expression)
{
    clear();

    auto fail = [this]() { clear(); return false; };

    string s;
    for (char c : expression)
        if (c != ' ' && c != '\t') s += c;

    if (s.empty()) return false;

    size_t i = 0;

    while (i < s.length())
    {
        double sign = 1.0;
        if (s[i] == '+' || s[i] == '-') sign = (s[i++] == '-') ? -1.0 : 1.0;
        if (i >= s.length()) return fail();

        const char* start = s.c_str() + i;
        char* end = nullptr;
        double coefficient = strtod(start, &end);
        bool hasNumber = (end != start);

        if (hasNumber) i += end - start;
        else coefficient = 1.0;

        int exponent = 0;

        if (i < s.length() && (s[i] == 'x' || s[i] == 'X'))
        {
            exponent = 1;
            i++;

            if (i < s.length() && s[i] == '^')
            {
                size_t from = ++i;
                while (i < s.length() && s[i] >= '0' && s[i] <= '9') i++;
                if (from == i) return fail();

                try { exponent = stoi(s.substr(from, i - from)); }
                catch (...) { return fail(); }
            }
        }
        else if (!hasNumber) return fail();

        if (i < s.length() && s[i] != '+' && s[i] != '-') return fail();

        insertTerm(sign * coefficient, exponent);
    }

    return true;
}

bool Polynomial::setEquation(const string& equation)
{
    size_t eq = equation.find('=');
    if (eq == string::npos || equation.find('=', eq + 1) != string::npos) return false;

    string leftSide = equation.substr(0, eq), rightSide = equation.substr(eq + 1);
    if (leftSide.empty() || rightSide.empty()) return false;

    Polynomial left, right;
    if (!left.setExpression(leftSide) || !right.setExpression(rightSide)) return false;

    *this = left.subtract(right);
    return true;
}

// ================= INFO / DISPLAY =================

bool Polynomial::isZero() const { return head == nullptr; }

int Polynomial::degree() const { return head ? head->exponent : 0; }

void Polynomial::display() const { cout << toString(); }

string Polynomial::toString() const
{
    if (!head) return "0";

    ostringstream out;

    for (Node* p = head; p; p = p->next)
    {
        double c = p->coefficient;

        if (p != head) out << (c >= 0 ? " + " : " - ");
        else if (c < 0) out << "-";

        string number = formatNumber(fabs(c));

        if (p->exponent == 0 || number != "1") out << number;
        if (p->exponent > 0) out << "x";
        if (p->exponent > 1) out << "^" << p->exponent;
    }

    return out.str();
}

// ================= ARITHMETIC =================

Polynomial Polynomial::add(const Polynomial& other) const
{
    Polynomial result = *this;
    for (Node* b = other.head; b; b = b->next)
        result.insertTerm(b->coefficient, b->exponent);
    return result;
}

Polynomial Polynomial::subtract(const Polynomial& other) const
{
    Polynomial result = *this;
    for (Node* b = other.head; b; b = b->next)
        result.insertTerm(-b->coefficient, b->exponent);
    return result;
}

Polynomial Polynomial::multiply(const Polynomial& other) const
{
    Polynomial result;
    for (Node* a = head; a; a = a->next)
        for (Node* b = other.head; b; b = b->next)
            result.insertTerm(a->coefficient * b->coefficient, a->exponent + b->exponent);
    return result;
}

pair<Polynomial, Polynomial> Polynomial::divide(const Polynomial& divisor) const
{
    if (divisor.isZero()) throw invalid_argument("Cannot divide by zero polynomial.");

    Polynomial quotient, remainder = *this;

    while (!remainder.isZero() && remainder.degree() >= divisor.degree())
    {
        Polynomial term;
        term.insertTerm(remainder.head->coefficient / divisor.head->coefficient,
            remainder.degree() - divisor.degree());

        quotient = quotient.add(term);
        remainder = remainder.subtract(term.multiply(divisor));
    }

    return make_pair(quotient, remainder);
}

// ================= CALCULUS =================

Polynomial Polynomial::derivative() const
{
    Polynomial result;
    for (Node* p = head; p; p = p->next)
        if (p->exponent > 0)
            result.insertTerm(p->coefficient * p->exponent, p->exponent - 1);
    return result;
}

Polynomial Polynomial::integration() const
{
    Polynomial result; // the constant C is not stored
    for (Node* p = head; p; p = p->next)
        result.insertTerm(p->coefficient / (p->exponent + 1), p->exponent + 1);
    return result;
}

double Polynomial::evaluate(double x) const
{
    double result = 0.0;
    for (Node* p = head; p; p = p->next)
        result += p->coefficient * pow(x, p->exponent);
    return result;
}

// ================= ROOTS (Durand-Kerner) =================

vector<complex<double>> Polynomial::findRoots() const
{
    vector<complex<double>> roots;
    int n = degree();

    if (isZero() || n == 0 || n > 50) return roots;

    vector<double> c(n + 1, 0.0);
    for (Node* p = head; p; p = p->next) c[p->exponent] = p->coefficient;
    for (int i = 0; i <= n; i++) c[i] /= c[n];

    if (n == 1)
    {
        roots.push_back(complex<double>(-c[0], 0.0));
        return roots;
    }

    double radius = 1.0;
    for (int i = 0; i < n; i++) radius = max(radius, 1.0 + fabs(c[i]));
    for (int i = 0; i < n; i++) roots.push_back(polar(radius, 2.0 * acos(-1.0) * (i + 0.25) / n));

    for (int iteration = 0; iteration < 5000; iteration++)
    {
        double largestChange = 0.0;

        for (int i = 0; i < n; i++)
        {
            complex<double> z = roots[i], value = c[n], denominator(1.0, 0.0);

            for (int j = n - 1; j >= 0; j--) value = value * z + c[j];
            for (int j = 0; j < n; j++)
                if (i != j) denominator *= (z - roots[j]);

            if (abs(denominator) < 1e-18) denominator += complex<double>(1e-12, 1e-12);

            complex<double> change = value / denominator;
            roots[i] = z - change;
            largestChange = max(largestChange, abs(change));
        }

        if (largestChange < 1e-10) break;
    }

    return roots;
}

// Gets the roots, or prints the right message and returns false
static bool prepareRoots(const Polynomial& p, vector<complex<double>>& roots,
    const string& zeroMsg, const string& constantMsg, const string& failMsg)
{
    string msg = p.isZero() ? zeroMsg : p.degree() == 0 ? constantMsg : "";

    if (msg.empty())
    {
        roots = p.findRoots();
        if (roots.empty()) msg = failMsg;
    }

    if (msg.empty()) return true;

    cout << msg;
    return false;
}

void Polynomial::solve() const
{
    vector<complex<double>> roots;

    if (!prepareRoots(*this, roots, "Every real number is a solution.\n", "No solution.\n",
        "Could not calculate the roots.\n"))
        return;

    cout << "Roots:\n";
    for (size_t i = 0; i < roots.size(); i++)
        cout << "x" << i + 1 << " = " << formatComplex(roots[i]) << endl;

    cout << "\n(Roots are numerical approximations.)\n";
}

void Polynomial::factorize() const
{
    vector<complex<double>> roots;

    if (!prepareRoots(*this, roots, "Zero polynomial cannot be factorized normally.\n",
        "Constant polynomial: " + toString() + "\n", "Could not calculate factors.\n"))
        return;

    string leading = formatNumber(head->coefficient);

    cout << "Factored form:\n  ";
    if (leading == "-1") cout << "-";
    else if (leading != "1") cout << leading << " ";

    for (const auto& r : roots) cout << factorString(r);

    cout << "\n\n(Factors are numerical approximations.)\n";
}

// ================= FILES =================

bool Polynomial::saveToFile(const string& filename) const
{
    ofstream file(filename);
    if (!file.is_open()) return false;

    for (Node* p = head; p; p = p->next)
        file << setprecision(17) << p->coefficient << " " << p->exponent << endl;

    return true;
}

bool Polynomial::loadFromFile(const string& filename)
{
    ifstream file(filename);
    if (!file.is_open()) return false;

    Polynomial loaded;
    double coefficient;
    int exponent;

    while (file >> coefficient >> exponent)
    {
        if (exponent < 0) return false;
        loaded.insertTerm(coefficient, exponent);
    }

    if (!file.eof()) return false;

    *this = loaded;
    return true;
}

// ================= QT HELPERS (return strings instead of using cout) =================

vector<pair<double, int>> Polynomial::getTerms() const
{
    vector<pair<double, int>> terms;
    for (Node* p = head; p; p = p->next)
        terms.push_back(make_pair(p->coefficient, p->exponent));
    return terms;
}

string Polynomial::solveToString() const
{
    if (isZero()) return "Every real number is a solution.";
    if (degree() == 0) return "No solution.";

    vector<complex<double>> roots = findRoots();
    if (roots.empty()) return "Could not calculate the roots.";

    ostringstream out;
    out << "Roots:\n";
    for (size_t i = 0; i < roots.size(); i++)
        out << "x" << i + 1 << " = " << formatComplex(roots[i]) << "\n";

    out << "\n(Roots are numerical approximations.)";
    return out.str();
}

string Polynomial::factorizeToString() const
{
    if (isZero()) return "Zero polynomial cannot be factorized normally.";
    if (degree() == 0) return "Constant polynomial: " + toString();

    vector<complex<double>> roots = findRoots();
    if (roots.empty()) return "Could not calculate factors.";

    string leading = formatNumber(head->coefficient);

    ostringstream out;
    out << "Factored form:\n  ";
    if (leading == "-1") out << "-";
    else if (leading != "1") out << leading << " ";

    for (const auto& r : roots) out << factorString(r);

    out << "\n\n(Factors are numerical approximations.)";
    return out.str();
}