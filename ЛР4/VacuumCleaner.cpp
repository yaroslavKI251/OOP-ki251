// VacuumCleaner.cpp — реалізація перевантажених операторів
#include "VacuumCleaner.h"
#include <iomanip>

void VacuumCleaner::updateLamp() { overflowLamp = GetFillPercent() > LAMP_LEVEL * 100.0; }

VacuumCleaner::VacuumCleaner()
    : mainsOn(false), motorOn(false), overflowLamp(false), power(MIN_POWER), dust(0), area(0), dustK(0) {}

VacuumCleaner::VacuumCleaner(int powerW, double dustL) : VacuumCleaner() {
    SetPower(powerW);
    dust = (dustL < 0) ? 0 : (dustL > CAPACITY ? CAPACITY : dustL);
    updateLamp();
}

bool VacuumCleaner::SetPower(int powerW) {
    if (powerW < MIN_POWER || powerW > MAX_POWER) return false;
    power = powerW;
    return true;
}

// v = true — увімкнути в мережу; v = false — вимкнути (двигун також зупиняється)
VacuumCleaner& VacuumCleaner::operator=(bool plugged) {
    mainsOn = plugged;
    if (!plugged) motorOn = false;
    return *this;
}

// v++ — увімкнути двигун (якщо є живлення і контейнер не заповнений на 100 %)
VacuumCleaner VacuumCleaner::operator++(int) {
    VacuumCleaner old(*this);
    if (mainsOn) {
        updateLamp();
        motorOn = GetFillPercent() < 100.0;
    }
    return old;
}

// v-- — вимкнути двигун і додати зібраний пил V = S·k
VacuumCleaner VacuumCleaner::operator--(int) {
    VacuumCleaner old(*this);
    if (motorOn) {
        motorOn = false;
        dust += area * dustK;
        if (dust > CAPACITY) dust = CAPACITY;
        updateLamp();
    }
    return old;
}

// --v — очистити контейнер пилу
VacuumCleaner& VacuumCleaner::operator--() {
    dust = 0;
    updateLamp();
    return *this;
}

std::ostream& operator<<(std::ostream& os, const VacuumCleaner& v) {
    std::ios::fmtflags f = os.flags();      // зберігаємо формат потоку,
    std::streamsize pr = os.precision();    // щоб не зіпсувати подальше виведення
    os << std::fixed << std::setprecision(2)
       << "[мережа: " << (v.mainsOn ? "так" : "ні")
       << " | двигун: " << (v.motorOn ? "працює" : "стоп")
       << " | " << v.power << " Вт | пил: " << v.dust << " л ("
       << std::setprecision(0) << v.GetFillPercent() << " %) | індикатор: "
       << (v.overflowLamp ? "СВІТИТЬСЯ" : "вимк.") << "]";
    os.flags(f);
    os.precision(pr);
    return os;
}
