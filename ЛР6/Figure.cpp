// Figure.cpp — реалізація поліморфних методів
#include "Figure.h"
#include "Tee.h"
#include <cmath>
#include <sstream>
#include <iomanip>

extern Tee out;

Figure::~Figure() { out << "~Figure" << std::endl; }

std::string Figure::Describe() const {
    std::ostringstream s;
    s << std::fixed << std::setprecision(2)
      << Name() << ": P = " << Perimeter() << ", S = " << Area();   // виклики через таблицю віртуальних методів
    return s.str();
}

// ---------- Triangle ----------
bool Triangle::isValid(double x, double y, double z) {
    return x > 0 && y > 0 && z > 0 && x + y > z && x + z > y && y + z > x;
}
Triangle::Triangle(double x, double y, double z) : a(1), b(1), c(1) { SetSides(x, y, z); }
Triangle::~Triangle() { out << "~Triangle -> "; }

bool Triangle::SetSides(double x, double y, double z) {
    if (!isValid(x, y, z)) return false;
    a = x; b = y; c = z;
    return true;
}
double Triangle::Perimeter() const { return a + b + c; }
double Triangle::Area() const {
    double p = Perimeter() / 2.0;
    return std::sqrt(p * (p - a) * (p - b) * (p - c));
}
std::string Triangle::Kind() const { return "Triangle::Kind()"; }
std::string RightTriangle::Kind() const { return "RightTriangle::Kind()"; }

std::string Triangle::Sides() const {
    std::ostringstream s;
    s << std::fixed << std::setprecision(2) << "(" << a << ", " << b << ", " << c << ")";
    return s.str();
}

// ---------- IsoscelesTriangle ----------
IsoscelesTriangle::IsoscelesTriangle(double base, double side) : Triangle(side, side, base) {}
IsoscelesTriangle::~IsoscelesTriangle() { out << "~IsoscelesTriangle -> "; }
double IsoscelesTriangle::Perimeter() const { return 2 * a + c; }
double IsoscelesTriangle::Area() const { return c * std::sqrt(a * a - c * c / 4.0) / 2.0; }

// ---------- RightTriangle ----------
RightTriangle::RightTriangle(double leg1, double leg2)
    : Triangle(leg1, leg2, std::sqrt(leg1 * leg1 + leg2 * leg2)) {}
RightTriangle::~RightTriangle() { out << "~RightTriangle -> "; }
double RightTriangle::Perimeter() const { return a + b + c; }
double RightTriangle::Area() const { return a * b / 2.0; }
