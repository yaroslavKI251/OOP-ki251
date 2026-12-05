// VacuumCleaner.h — клас «Пилосос з регулятором потужності» з перевантаженими операторами (ЛР4, варіант 7)
//   =  (true/false) — увімкнення / вимкнення мережі
//   постфіксний ++  — увімкнення двигуна
//   постфіксний --  — вимкнення двигуна (додається пил V = S·k за параметрами SetCleaning)
//   префіксний  --  — очищення контейнера пилу
//   << (дружня функція) — виведення стану в потік
#pragma once
#include <string>
#include <ostream>

class VacuumCleaner {
private:
    bool   mainsOn;
    bool   motorOn;
    bool   overflowLamp;
    int    power;
    double dust;
    double area;       // площа прибирання S, м² (для оператора --)
    double dustK;      // коефіцієнт запиленості k, л/м²

    void updateLamp();

public:
    static constexpr int MIN_POWER = 1000;
    static constexpr int MAX_POWER = 1500;
    static constexpr double CAPACITY = 2.0;
    static constexpr double LAMP_LEVEL = 0.9;

    // ---- конструктори (з ЛР3) ----
    VacuumCleaner();
    VacuumCleaner(int powerW, double dustL);
    VacuumCleaner(const VacuumCleaner& other) = default;

    // ---- перевантажені оператори ----
    VacuumCleaner& operator=(bool plugged);      // v = true / v = false
    VacuumCleaner& operator=(const VacuumCleaner& other) = default;
    VacuumCleaner  operator++(int);              // v++  (повертає попередній стан)
    VacuumCleaner  operator--(int);              // v--  (повертає попередній стан)
    VacuumCleaner& operator--();                 // --v
    friend std::ostream& operator<<(std::ostream& os, const VacuumCleaner& v);

    // ---- звичайні методи ----
    void   SetCleaning(double areaM2, double k) { area = areaM2; dustK = k; }
    bool   SetPower(int powerW);
    int    GetPower() const       { return power; }
    double GetDust() const        { return dust; }
    double GetFillPercent() const { return dust / CAPACITY * 100.0; }
    bool   IsMainsOn() const      { return mainsOn; }
    bool   IsMotorOn() const      { return motorOn; }
    bool   IsOverflowLamp() const { return overflowLamp; }
};
