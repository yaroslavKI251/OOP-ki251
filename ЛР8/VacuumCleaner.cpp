// VacuumCleaner.cpp — реалізація методів, що генерують виключення
#include "VacuumCleaner.h"
#include <iomanip>
#include <sstream>
#include <stdexcept>

void VacuumCleaner::updateLamp() { overflowLamp = GetFillPercent() > LAMP_LEVEL * 100.0; }

VacuumCleaner::VacuumCleaner() : mainsOn(false), motorOn(false), overflowLamp(false), power(MIN_POWER), dust(0) {}

VacuumCleaner::VacuumCleaner(int powerW, double dustL) : VacuumCleaner() {
    if (dustL < 0 || dustL > CAPACITY)
        throw std::invalid_argument("початковий об'єм пилу має бути в межах 0…2 л");
    SetPower(powerW);
    dust = dustL;
    updateLamp();
}

void VacuumCleaner::SetPower(int powerW) {
    if (powerW < MIN_POWER || powerW > MAX_POWER)
        throw std::out_of_range("потужність " + std::to_string(powerW) + " Вт поза межами 1000…1500 Вт");
    power = powerW;
}

void VacuumCleaner::TurnOn() {
    if (!mainsOn) throw std::logic_error("немає живлення — спочатку увімкніть пилосос у мережу");
    updateLamp();
    if (GetFillPercent() >= 100.0) {
        motorOn = false;
        throw DustOverflowException("контейнер пилу заповнено на 100 % — двигун не запускається", dust, 0.0);
    }
    motorOn = true;
}

void VacuumCleaner::TurnOff(double area, double k) {
    if (!motorOn) return;
    motorOn = false;
    dust += area * k;
    if (dust > CAPACITY) {                    // пил не вмістився
        double lost = dust - CAPACITY;
        dust = CAPACITY;
        updateLamp();
        std::ostringstream m;
        m << std::fixed << std::setprecision(2) << "переповнення контейнера пилу: не вмістилося " << lost << " л";
        throw DustOverflowException(m.str(), dust, lost);
    }
    updateLamp();
}

std::ostream& operator<<(std::ostream& os, const VacuumCleaner& v) {
    std::ios::fmtflags f = os.flags();
    std::streamsize pr = os.precision();
    os << std::fixed << std::setprecision(2) << "[мережа: " << (v.mainsOn ? "так" : "ні")
       << " | двигун: " << (v.motorOn ? "працює" : "стоп") << " | " << v.power << " Вт | пил: " << v.dust
       << " л (" << std::setprecision(0) << v.GetFillPercent() << " %) | індикатор: "
       << (v.overflowLamp ? "СВІТИТЬСЯ" : "вимк.") << "]";
    os.flags(f);
    os.precision(pr);
    return os;
}
