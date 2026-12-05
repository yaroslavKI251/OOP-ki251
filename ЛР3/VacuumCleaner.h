// VacuumCleaner.h — клас «Пилосос з регулятором потужності» з конструкторами (ЛР3, завдання 1)
#pragma once
#include <string>

class VacuumCleaner {
private:
    bool   mainsOn;        // стан мережі
    bool   motorOn;        // стан двигуна
    bool   overflowLamp;   // індикатор переповнення контейнера
    int    power;          // потужність, Вт (1000…1500)
    double dust;           // пил у контейнері, л (0…2)
    std::string name;      // назва екземпляра — щоб бачити, який об'єкт створюється/знищується

    void updateLamp();

public:
    static constexpr int MIN_POWER = 1000;
    static constexpr int MAX_POWER = 1500;
    static constexpr double CAPACITY = 2.0;
    static constexpr double LAMP_LEVEL = 0.9;

    // ---- конструктори та деструктор ----
    VacuumCleaner();                                          // за замовчуванням
    VacuumCleaner(const std::string& nm, int powerW, double dustL);   // ініціалізації
    VacuumCleaner(const VacuumCleaner& other);                // копіювання
    ~VacuumCleaner();                                         // деструктор

    // ---- методи з ЛР2 ----
    void PlugIn();
    void Unplug();
    bool TurnOn();
    void TurnOff(double area, double k);
    void EmptyContainer();
    bool SetPower(int powerW);
    void SetName(const std::string& nm) { name = nm; }

    int    GetPower() const       { return power; }
    double GetDust() const        { return dust; }
    double GetFillPercent() const { return dust / CAPACITY * 100.0; }
    bool   IsMainsOn() const      { return mainsOn; }
    bool   IsMotorOn() const      { return motorOn; }
    const std::string& GetName() const { return name; }
    std::string ToString() const;
};
