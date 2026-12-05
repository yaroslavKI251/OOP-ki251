// ЛР6. Реалізація динамічного поліморфізму. Варіант 7.
// Фігури зчитуються з input.txt у масив вказівників на абстрактний клас Figure;
// площа і периметр обчислюються через віртуальні методи. Результат — на екран і в output.txt.
#include <windows.h>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <vector>
#include <string>
#include "Tee.h"
#include "Figure.h"

Tee out("output.txt");

// Доповнення рядка UTF-8 пробілами до заданої кількості символів (setw рахує байти, а не літери)
static std::string Pad(const std::string& s, size_t width) {
    size_t chars = 0;
    for (unsigned char ch : s) if ((ch & 0xC0) != 0x80) ++chars;
    return chars < width ? s + std::string(width - chars, ' ') : s;
}

// Функція працює з будь-яким нащадком Figure — конкретний метод визначається під час виконання
static void PrintFigure(const Figure& f) {
    out << "   " << f.Describe() << std::endl;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    std::ifstream in("input.txt");
    if (!in) { out << "Не вдалося відкрити input.txt" << std::endl; return 1; }
    out << std::fixed << std::setprecision(2);
    out << "ЛР6 — динамічний поліморфізм: Figure* -> Triangle / IsoscelesTriangle / RightTriangle" << std::endl;

    std::vector<Figure*> figures;               // масив вказівників на базовий (абстрактний) клас
    std::string line;
    while (std::getline(in, line)) {
        std::istringstream s(line);
        std::string type; double x, y, z;
        if (!(s >> type) || type[0] == '#') continue;
        if (type == "tri")        { s >> x >> y >> z; figures.push_back(new Triangle(x, y, z)); }
        else if (type == "iso")   { s >> x >> y;      figures.push_back(new IsoscelesTriangle(x, y)); }
        else if (type == "right") { s >> x >> y;      figures.push_back(new RightTriangle(x, y)); }
    }

    out << std::endl << "1) Виклик віртуальних методів через вказівник Figure*:" << std::endl;
    double totalArea = 0;
    for (size_t i = 0; i < figures.size(); ++i) {
        Figure* f = figures[i];
        Triangle* t = dynamic_cast<Triangle*>(f);
        out << "   [" << i + 1 << "] " << Pad(f->Name(), 22)
            << " сторони " << t->Sides() << "   P = " << std::setw(6) << f->Perimeter()
            << "   S = " << std::setw(6) << f->Area() << std::endl;
        totalArea += f->Area();
    }
    out << "   Сумарна площа: " << totalArea << std::endl;

    out << std::endl << "2) Виклик через посилання на базовий клас:" << std::endl;
    for (Figure* f : figures) PrintFigure(*f);

    out << std::endl << "3) Статичне і динамічне зв'язування (Triangle* t = new RightTriangle(5, 12)):" << std::endl;
    RightTriangle* r = new RightTriangle(5, 12);
    Triangle* t = r;
    out << "   t->Name() — віртуальний:     " << t->Name() << std::endl;
    out << "   t->Kind() — невіртуальний:   " << t->Kind() << "   <- обрано за типом вказівника" << std::endl;
    out << "   r->Kind():                   " << r->Kind() << std::endl;
    out << "   t->Area() = " << t->Area() << " (a·b/2),  t->Triangle::Area() = " << t->Triangle::Area() << " (Герон)" << std::endl;
    out << "   delete t: ";
    delete t;                                     // через вказівник на Triangle — теж уся ланка деструкторів

    out << std::endl << "4) Видалення через Figure* — віртуальний деструктор викликає всю ланку:" << std::endl;
    for (size_t i = 0; i < figures.size(); ++i) {
        out << "   delete [" << i + 1 << "]: ";
        delete figures[i];
    }
    figures.clear();
    out << std::endl << "Кінець програми. Результати збережено в output.txt" << std::endl;
    return 0;
}
