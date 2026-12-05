// VacuumCleaner.h — специфікація класу «Пилосос з регулятором потужності» (ЛР2, варіант 7)
#pragma once
#include <string>

class VacuumCleaner {
private:
    // ---- властивості (закриті дані, доступ лише через методи) ----
    bool   mainsOn;        // стан мережі: увімкнено в розетку / ні
    bool   motorOn;        // стан двигуна: працює / ні
    bool   overflowLamp;   // індикатор переповнення контейнера пилу
    int    power;          // потужність, Вт (1000…1500)
    double dust;           // об'єм пилу в контейнері, л (0…2)

    void updateLamp();     // службовий метод: перерахунок індикатора

public:
    // ---- константи класу ----
    static constexpr int MIN_POWER = 1000;
    static constexpr int MAX_POWER = 1500;
    static constexpr double CAPACITY = 2.0;      // місткість контейнера, л
    static constexpr double LAMP_LEVEL = 0.9;    // поріг індикатора — 90 %

    // ---- ініціалізація (конструктори з'являться в ЛР3) ----
    void Init(int powerW, double dustL);

    // ---- методи за завданням ----
    void PlugIn();                               // увімкнути в мережу
    void Unplug();                               // вимкнути з мережі (двигун теж зупиняється)
    bool TurnOn();                               // увімкнути двигун
    void TurnOff(double area, double k);         // вимкнути двигун, додати пил V = S·k
    void EmptyContainer();                       // очистити контейнер

    // ---- регулятор потужності та доступ до властивостей ----
    bool   SetPower(int powerW);
    int    GetPower() const       { return power; }
    double GetDust() const        { return dust; }
    double GetFillPercent() const { return dust / CAPACITY * 100.0; }
    bool   IsMainsOn() const      { return mainsOn; }
    bool   IsMotorOn() const      { return motorOn; }
    bool   IsOverflowLamp() const { return overflowLamp; }

    std::string ToString() const;                // стан об'єкта одним рядком
};
