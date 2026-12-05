// VacuumCleaner.cpp — реалізація методів класу VacuumCleaner
#include "VacuumCleaner.h"
#include <sstream>
#include <iomanip>

void VacuumCleaner::updateLamp() {
    overflowLamp = GetFillPercent() > LAMP_LEVEL * 100.0;
}

void VacuumCleaner::Init(int powerW, double dustL) {
    mainsOn = false;
    motorOn = false;
    power = MIN_POWER;
    SetPower(powerW);
    dust = (dustL < 0) ? 0 : (dustL > CAPACITY ? CAPACITY : dustL);
    updateLamp();
}

void VacuumCleaner::PlugIn() {
    mainsOn = true;
}

void VacuumCleaner::Unplug() {
    mainsOn = false;
    motorOn = false;            // без живлення двигун зупиняється
}

bool VacuumCleaner::TurnOn() {
    if (!mainsOn) return false;             // немає живлення
    updateLamp();                           // > 90 % — індикатор світиться
    if (GetFillPercent() >= 100.0) {        // контейнер повний — двигун не запускається
        motorOn = false;
        return false;
    }
    motorOn = true;
    return true;
}

void VacuumCleaner::TurnOff(double area, double k) {
    if (!motorOn) return;
    motorOn = false;
    dust += area * k;                       // V = S · k
    if (dust > CAPACITY) dust = CAPACITY;   // більше, ніж уміщує контейнер, не збереться
    updateLamp();
}

void VacuumCleaner::EmptyContainer() {
    dust = 0;
    updateLamp();
}

bool VacuumCleaner::SetPower(int powerW) {
    if (powerW < MIN_POWER || powerW > MAX_POWER) return false;
    power = powerW;
    return true;
}

std::string VacuumCleaner::ToString() const {
    std::ostringstream s;
    s << std::fixed << std::setprecision(2)
      << "мережа: " << (mainsOn ? "так" : "ні")
      << " | двигун: " << (motorOn ? "працює" : "стоп")
      << " | потужність: " << power << " Вт"
      << " | пил: " << dust << " л (" << std::setprecision(0) << GetFillPercent() << " %)"
      << " | індикатор: " << (overflowLamp ? "СВІТИТЬСЯ" : "вимк.");
    return s.str();
}
