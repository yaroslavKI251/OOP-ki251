// VacuumCleaner.cpp — реалізація класу з конструкторами
#include "VacuumCleaner.h"
#include "Tee.h"
#include <sstream>
#include <iomanip>

extern Tee out;   // спільний потік виведення (екран + файл), оголошений у main.cpp

void VacuumCleaner::updateLamp() { overflowLamp = GetFillPercent() > LAMP_LEVEL * 100.0; }

// Конструктор за замовчуванням: мінімальна потужність, порожній контейнер, усе вимкнено
VacuumCleaner::VacuumCleaner()
    : mainsOn(false), motorOn(false), overflowLamp(false), power(MIN_POWER), dust(0.0), name("без назви") {
    out << "   [конструктор за замовчуванням] " << name << std::endl;
}

// Конструктор ініціалізації: значення перевіряються і обмежуються допустимими межами
VacuumCleaner::VacuumCleaner(const std::string& nm, int powerW, double dustL)
    : mainsOn(false), motorOn(false), overflowLamp(false), power(MIN_POWER), dust(0.0), name(nm) {
    SetPower(powerW);
    dust = (dustL < 0) ? 0 : (dustL > CAPACITY ? CAPACITY : dustL);
    updateLamp();
    out << "   [конструктор ініціалізації] " << name << std::endl;
}

// Конструктор копіювання: новий об'єкт отримує той самий стан, що й оригінал
VacuumCleaner::VacuumCleaner(const VacuumCleaner& other)
    : mainsOn(other.mainsOn), motorOn(other.motorOn), overflowLamp(other.overflowLamp),
      power(other.power), dust(other.dust), name(other.name + " (копія)") {
    out << "   [конструктор копіювання] " << name << std::endl;
}

VacuumCleaner::~VacuumCleaner() {
    out << "   [деструктор] " << name << std::endl;
}

void VacuumCleaner::PlugIn() { mainsOn = true; }
void VacuumCleaner::Unplug() { mainsOn = false; motorOn = false; }

bool VacuumCleaner::TurnOn() {
    if (!mainsOn) return false;
    updateLamp();
    if (GetFillPercent() >= 100.0) { motorOn = false; return false; }
    motorOn = true;
    return true;
}

void VacuumCleaner::TurnOff(double area, double k) {
    if (!motorOn) return;
    motorOn = false;
    dust += area * k;
    if (dust > CAPACITY) dust = CAPACITY;
    updateLamp();
}

void VacuumCleaner::EmptyContainer() { dust = 0; updateLamp(); }

bool VacuumCleaner::SetPower(int powerW) {
    if (powerW < MIN_POWER || powerW > MAX_POWER) return false;
    power = powerW;
    return true;
}

std::string VacuumCleaner::ToString() const {
    std::ostringstream s;
    s << std::fixed << std::setprecision(2) << name << ": мережа " << (mainsOn ? "так" : "ні")
      << ", двигун " << (motorOn ? "працює" : "стоп") << ", " << power << " Вт, пил " << dust << " л ("
      << std::setprecision(0) << GetFillPercent() << " %), індикатор " << (overflowLamp ? "СВІТИТЬСЯ" : "вимк.");
    return s.str();
}
