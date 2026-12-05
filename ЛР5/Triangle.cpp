// Triangle.cpp — реалізація ієрархії трикутників
#include "Triangle.h"
#include "Tee.h"
#include <cmath>
#include <sstream>
#include <iomanip>

extern Tee out;

// ---------------- Triangle ----------------
bool Triangle::isValid(double x, double y, double z) {
    return x > 0 && y > 0 && z > 0 && x + y > z && x + z > y && y + z > x;
}

Triangle::Triangle() : a(1), b(1), c(1) {
    out << "   конструктор Triangle()" << std::endl;
}

Triangle::Triangle(double x, double y, double z) : a(1), b(1), c(1) {
    if (!SetSides(x, y, z))
        out << "   ! сторони " << x << ", " << y << ", " << z << " не утворюють трикутник — залишено 1, 1, 1" << std::endl;
    out << "   конструктор Triangle(" << a << ", " << b << ", " << c << ")" << std::endl;
}

Triangle::~Triangle() { out << "   деструктор Triangle" << std::endl; }

bool Triangle::SetSides(double x, double y, double z) {
    if (!isValid(x, y, z)) return false;
    a = x; b = y; c = z;
    return true;
}

std::string Triangle::SidesToString() const {
    std::ostringstream s;
    s << std::fixed << std::setprecision(2) << "a = " << a << ", b = " << b << ", c = " << c;
    return s.str();
}

// ---------------- IsoscelesTriangle ----------------
// Спочатку викликається конструктор базового класу, потім тіло похідного
IsoscelesTriangle::IsoscelesTriangle(double base, double side) : Triangle(side, side, base) {
    out << "   конструктор IsoscelesTriangle(основа " << base << ", бічна " << side << ")" << std::endl;
}
IsoscelesTriangle::~IsoscelesTriangle() { out << "   деструктор IsoscelesTriangle" << std::endl; }

bool IsoscelesTriangle::SetSides(double base, double side) {
    return Triangle::SetSides(side, side, base);     // виклик методу базового класу
}

double IsoscelesTriangle::Height() const { return std::sqrt(a * a - c * c / 4.0); }
double IsoscelesTriangle::Perimeter() const { return 2 * a + c; }
double IsoscelesTriangle::Area() const { return c * Height() / 2.0; }

// ---------------- RightTriangle ----------------
RightTriangle::RightTriangle(double leg1, double leg2)
    : Triangle(leg1, leg2, std::sqrt(leg1 * leg1 + leg2 * leg2)) {
    out << "   конструктор RightTriangle(катети " << leg1 << ", " << leg2 << ")" << std::endl;
}
RightTriangle::~RightTriangle() { out << "   деструктор RightTriangle" << std::endl; }

bool RightTriangle::SetLegs(double leg1, double leg2) {
    return Triangle::SetSides(leg1, leg2, std::sqrt(leg1 * leg1 + leg2 * leg2));
}

double RightTriangle::HeightToHypotenuse() const { return a * b / c; }
double RightTriangle::Perimeter() const { return a + b + c; }
double RightTriangle::Area() const { return a * b / 2.0; }
