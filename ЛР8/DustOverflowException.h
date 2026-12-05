// DustOverflowException.h — клас виключення «Переповнення контейнера пилу» (ЛР8, варіант 7)
#pragma once
#include <stdexcept>
#include <string>

class DustOverflowException : public std::runtime_error {
private:
    double dust;       // об'єм пилу на момент виникнення ситуації, л
    double lost;       // пил, який не вмістився в контейнер, л
public:
    DustOverflowException(const std::string& msg, double dustL, double lostL)
        : std::runtime_error(msg), dust(dustL), lost(lostL) {}
    double GetDust() const { return dust; }
    double GetLost() const { return lost; }
};
