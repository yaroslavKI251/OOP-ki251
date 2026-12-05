// DynString.cpp — реалізація класу «Динамічний рядок»
#include "DynString.h"
#include "Tee.h"
#include <cstring>

extern Tee out;

DynString::DynString() : data(new char[1]), length(0) {
    data[0] = '\0';
    out << "   [DynString() — порожній рядок]" << std::endl;
}

DynString::DynString(const char* text) {
    length = std::strlen(text);
    data = new char[length + 1];
    std::memcpy(data, text, length + 1);
    out << "   [DynString(const char*) — \"" << data << "\", довжина " << length << "]" << std::endl;
}

DynString::DynString(size_t n, char fill) : data(new char[n + 1]), length(n) {
    for (size_t i = 0; i < n; ++i) data[i] = fill;
    data[n] = '\0';
    out << "   [DynString(size_t, char) — " << n << " символів '" << fill << "']" << std::endl;
}

// Глибоке копіювання: виділяється НОВИЙ масив, тож об'єкти не ділять спільну пам'ять
DynString::DynString(const DynString& other) : data(new char[other.length + 1]), length(other.length) {
    std::memcpy(data, other.data, length + 1);
    out << "   [DynString(const DynString&) — копія \"" << data << "\"]" << std::endl;
}

DynString::~DynString() {
    out << "   [~DynString — звільнено пам'ять рядка \"" << data << "\"]" << std::endl;
    delete[] data;
}

char DynString::GetChar(size_t pos) const {
    return (pos < length) ? data[pos] : '\0';
}

bool DynString::SetChar(size_t pos, char c) {
    if (pos >= length || c == '\0') return false;
    data[pos] = c;
    return true;
}

int DynString::Find(const char* sub) const {
    size_t m = std::strlen(sub);
    if (m == 0 || m > length) return NOT_FOUND;
    for (size_t i = 0; i + m <= length; ++i)
        if (std::strncmp(data + i, sub, m) == 0) return static_cast<int>(i);
    return NOT_FOUND;
}
