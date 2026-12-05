// VacuumCleaner.h — клас «Пилосос з регулятором потужності» з генеруванням виключень (ЛР8, варіант 7)
#pragma once
#include <string>
#include <ostream>
#include "DustOverflowException.h"

class VacuumCleaner {
private:
    bool   mainsOn;
    bool   motorOn;
    bool   overflowLamp;
    int    power;
    double dust;

    void updateLamp();

public:
    static constexpr int MIN_POWER = 1000;
    static constexpr int MAX_POWER = 1500;
    static constexpr double CAPACITY = 2.0;
    static constexpr double LAMP_LEVEL = 0.9;

    VacuumCleaner();
    VacuumCleaner(int powerW, double dustL);          // кидає std::invalid_argument

    void PlugIn()  { mainsOn = true; }
    void Unplug()  { mainsOn = false; motorOn = false; }
    void TurnOn();                                    // кидає DustOverflowException, std::logic_error
    void TurnOff(double area, double k);              // кидає DustOverflowException
    void EmptyContainer() { dust = 0; updateLamp(); }
    void SetPower(int powerW);                        // кидає std::out_of_range

    bool   IsMotorOn() const      { return motorOn; }
    double GetDust() const        { return dust; }
    double GetFillPercent() const { return dust / CAPACITY * 100.0; }
    friend std::ostream& operator<<(std::ostream& os, const VacuumCleaner& v);
};
