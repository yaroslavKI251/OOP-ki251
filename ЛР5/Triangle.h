// Triangle.h — ієрархія класів «Трикутник» (ЛР5, варіант 7)
//   Triangle            — базовий клас: довжини сторін, метод зміни сторін
//   IsoscelesTriangle   — рівнобічний (рівнобедрений) трикутник: периметр, площа
//   RightTriangle       — прямокутний трикутник: висота до гіпотенузи, периметр, площа
#pragma once
#include <string>

class Triangle {
protected:                       // доступні похідним класам, закриті для зовнішнього коду
    double a, b, c;              // довжини сторін

    static bool isValid(double x, double y, double z);   // нерівність трикутника

public:
    Triangle();
    Triangle(double x, double y, double z);
    ~Triangle();

    bool SetSides(double x, double y, double z);         // зміна довжин сторін
    double GetA() const { return a; }
    double GetB() const { return b; }
    double GetC() const { return c; }
    std::string SidesToString() const;
};

// Рівнобічний (рівнобедрений) трикутник: дві бічні сторони однакові, третя — основа
class IsoscelesTriangle : public Triangle {
public:
    IsoscelesTriangle(double base, double side);
    ~IsoscelesTriangle();

    bool   SetSides(double base, double side);  // перевизначення: зберігає рівність бічних сторін
    double Base() const { return c; }
    double Side() const { return a; }
    double Height() const;                       // висота до основи
    double Perimeter() const;
    double Area() const;
};

// Прямокутний трикутник: задається двома катетами, гіпотенуза обчислюється
class RightTriangle : public Triangle {
public:
    RightTriangle(double leg1, double leg2);
    ~RightTriangle();

    bool   SetLegs(double leg1, double leg2);
    double Hypotenuse() const { return c; }
    double HeightToHypotenuse() const;           // h = a·b / c
    double Perimeter() const;
    double Area() const;
};
