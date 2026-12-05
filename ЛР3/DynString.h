// DynString.h — клас «Динамічний рядок» (ЛР3, завдання 2, варіант 7)
// Рядок зберігається в динамічно виділеному масиві символів; характеристика — кількість символів.
#pragma once
#include <cstddef>

class DynString {
private:
    char*  data;      // динамічний масив символів (з '\0' у кінці)
    size_t length;    // кількість символів

public:
    static const int NOT_FOUND = -1;

    // ---- конструктори та деструктор ----
    DynString();                          // за замовчуванням — порожній рядок
    DynString(const char* text);          // з одним аргументом — копія C-рядка
    DynString(size_t n, char fill);       // з двома аргументами — n однакових символів
    DynString(const DynString& other);    // копіювання (глибоке)
    ~DynString();                         // звільнення пам'яті

    // ---- методи за завданням ----
    char GetChar(size_t pos) const;            // зчитати символ у заданій позиції
    bool SetChar(size_t pos, char c);          // записати символ у задану позицію
    int  Find(const char* sub) const;          // перша позиція підрядка або NOT_FOUND

    size_t Length() const { return length; }
    const char* CStr() const { return data; }
};
