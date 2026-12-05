// Tee.h — допоміжний клас для одночасного виведення на екран і у файл.
#pragma once
#include <iostream>
#include <fstream>
#include <string>

class Tee {
private:
    std::ofstream file;   // файл результатів
public:
    explicit Tee(const std::string& path) : file(path) {}
    bool IsOpen() const { return file.is_open(); }

    template <typename T>
    Tee& operator<<(const T& value) {      // будь-яке значення — і на екран, і у файл
        std::cout << value;
        file << value;
        return *this;
    }
    Tee& operator<<(std::ostream& (*manip)(std::ostream&)) {   // std::endl тощо
        std::cout << manip;
        file << manip;
        return *this;
    }
};
