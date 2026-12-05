// Figure.h — ієрархія з динамічним поліморфізмом (ЛР6, варіант 7)
//   Figure (абстрактний клас) -> Triangle -> IsoscelesTriangle, RightTriangle
// Поліморфні методи: Area() — обчислення площі, Perimeter() — обчислення периметра.
#pragma once
#include <string>

// Абстрактний клас: містить чисто віртуальні методи, об'єкти цього класу створити не можна
class Figure {
public:
    virtual double Area() const = 0;          // чисто віртуальний метод
    virtual double Perimeter() const = 0;     // чисто віртуальний метод
    virtual std::string Name() const = 0;
    virtual ~Figure();                        // віртуальний деструктор
    std::string Describe() const;             // НЕ віртуальний: спільний для всіх, але викликає віртуальні
};

class Triangle : public Figure {
protected:
    double a, b, c;
    static bool isValid(double x, double y, double z);
public:
    Triangle(double x, double y, double z);
    ~Triangle() override;
    bool SetSides(double x, double y, double z);
    double Area() const override;             // формула Герона — для довільного трикутника
    double Perimeter() const override;
    std::string Name() const override { return "трикутник"; }
    std::string Sides() const;
    std::string Kind() const;                 // НЕ віртуальний — для порівняння зі статичним зв'язуванням
};

class IsoscelesTriangle : public Triangle {
public:
    IsoscelesTriangle(double base, double side);
    ~IsoscelesTriangle() override;
    double Area() const override;             // основа · висота / 2
    double Perimeter() const override;        // 2 · бічна + основа
    std::string Name() const override { return "рівнобічний трикутник"; }
};

class RightTriangle : public Triangle {
public:
    RightTriangle(double leg1, double leg2);
    ~RightTriangle() override;
    double Area() const override;             // добуток катетів / 2
    double Perimeter() const override;
    double HeightToHypotenuse() const { return a * b / c; }
    std::string Kind() const;                 // приховує Triangle::Kind (не перевизначає!)
    std::string Name() const override { return "прямокутний трикутник"; }
};
