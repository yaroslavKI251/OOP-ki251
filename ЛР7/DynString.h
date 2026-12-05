// DynString.h — шаблон класу «Динамічний рядок» (ЛР7, варіант 7)
// Параметр шаблону TPos — «тип позиції»: тип, яким задаються довжина рядка, номер символу
// та результат пошуку підрядка (int, short, unsigned, long long, unsigned char тощо).
// Шаблон повністю визначений у заголовку, бо компілятор має бачити код під час інстанціювання.
#pragma once
#include <cstring>
#include <limits>
#include <type_traits>
#include <typeinfo>
#include <stdexcept>

template <typename TPos>
class DynString {
    static_assert(std::is_integral<TPos>::value, "TPos має бути цілочисельним типом");

private:
    char* data;      // динамічний масив символів
    TPos  length;    // кількість символів — має тип позиції

    // перевірка, що довжина вміщується в тип TPos
    static TPos checkedLength(size_t n) {
        if (n > static_cast<size_t>(std::numeric_limits<TPos>::max()))
            throw std::length_error("довжина рядка не вміщується в тип позиції");
        return static_cast<TPos>(n);
    }

public:
    // «не знайдено»: для знакових типів −1, для беззнакових — найбільше значення типу
    static constexpr TPos npos = std::is_signed<TPos>::value ? TPos(-1) : std::numeric_limits<TPos>::max();

    DynString() : data(new char[1]), length(0) { data[0] = '\0'; }

    DynString(const char* text) : data(nullptr), length(checkedLength(std::strlen(text))) {
        data = new char[static_cast<size_t>(length) + 1];
        std::memcpy(data, text, static_cast<size_t>(length) + 1);
    }

    DynString(TPos n, char fill) : data(nullptr), length(n < 0 ? 0 : n) {
        data = new char[static_cast<size_t>(length) + 1];
        std::memset(data, fill, static_cast<size_t>(length));
        data[static_cast<size_t>(length)] = '\0';
    }

    DynString(const DynString& other) : data(new char[static_cast<size_t>(other.length) + 1]), length(other.length) {
        std::memcpy(data, other.data, static_cast<size_t>(length) + 1);
    }

    ~DynString() { delete[] data; }

    DynString& operator=(const DynString&) = delete;   // присвоєння в завданні не потрібне

    // ---- методи за завданням: позиція має тип TPos ----
    bool InRange(TPos pos) const { return !(pos < 0) && pos < length; }

    char GetChar(TPos pos) const { return InRange(pos) ? data[static_cast<size_t>(pos)] : '\0'; }

    bool SetChar(TPos pos, char c) {
        if (!InRange(pos) || c == '\0') return false;
        data[static_cast<size_t>(pos)] = c;
        return true;
    }

    TPos Find(const char* sub) const {
        size_t m = std::strlen(sub), n = static_cast<size_t>(length);
        if (m == 0 || m > n) return npos;
        for (size_t i = 0; i + m <= n; ++i)
            if (std::strncmp(data + i, sub, m) == 0) return static_cast<TPos>(i);
        return npos;
    }

    TPos Length() const { return length; }
    const char* CStr() const { return data; }
};

// Читабельна назва типу позиції для виведення
template <typename T> const char* TypeName()        { return typeid(T).name(); }
template <> inline const char* TypeName<int>()           { return "int"; }
template <> inline const char* TypeName<short>()         { return "short"; }
template <> inline const char* TypeName<unsigned>()      { return "unsigned"; }
template <> inline const char* TypeName<long long>()     { return "long long"; }
template <> inline const char* TypeName<unsigned char>() { return "unsigned char"; }
