// ЛР5. Реалізація успадкування. Варіант 7 — ієрархія «Трикутник».
// Дані трикутників читаються з input.txt, результати — на екран і в output.txt.
#include <windows.h>
#include <fstream>
#include <iomanip>
#include "Tee.h"
#include "Triangle.h"

Tee out("output.txt");

int main() {
    SetConsoleOutputCP(CP_UTF8);
    std::ifstream in("input.txt");
    if (!in) { out << "Не вдалося відкрити input.txt" << std::endl; return 1; }

    double x, y, z, isoBase, isoSide, isoBase2, isoSide2, leg1, leg2, leg3, leg4;
    in >> x >> y >> z >> isoBase >> isoSide >> isoBase2 >> isoSide2 >> leg1 >> leg2 >> leg3 >> leg4;
    out << std::fixed << std::setprecision(2);
    out << "ЛР5 — успадкування: Triangle -> IsoscelesTriangle, RightTriangle (варіант 7)" << std::endl;

    out << std::endl << "1) Базовий клас Triangle" << std::endl;
    {
        Triangle t(x, y, z);
        out << "   " << t.SidesToString() << std::endl;
        out << "   SetSides(1, 2, 10): " << (t.SetSides(1, 2, 10) ? "змінено" : "відхилено — нерівність трикутника") << std::endl;
        out << "   SetSides(4, 5, 6): "  << (t.SetSides(4, 5, 6) ? "змінено" : "відхилено") << " -> " << t.SidesToString() << std::endl;
    }

    out << std::endl << "2) Рівнобічний трикутник (похідний від Triangle)" << std::endl;
    {
        IsoscelesTriangle iso(isoBase, isoSide);
        out << "   " << iso.SidesToString() << std::endl;
        out << "   висота = " << iso.Height() << ", периметр = " << iso.Perimeter() << ", площа = " << iso.Area() << std::endl;
        iso.SetSides(isoBase2, isoSide2);
        out << "   після SetSides(" << isoBase2 << ", " << isoSide2 << "): " << iso.SidesToString() << std::endl;
        out << "   периметр = " << iso.Perimeter() << ", площа = " << iso.Area() << std::endl;
    }

    out << std::endl << "3) Прямокутний трикутник (похідний від Triangle)" << std::endl;
    {
        RightTriangle r(leg1, leg2);
        out << "   " << r.SidesToString() << " (c — гіпотенуза)" << std::endl;
        out << "   висота до гіпотенузи = " << r.HeightToHypotenuse()
            << ", периметр = " << r.Perimeter() << ", площа = " << r.Area() << std::endl;
        r.SetLegs(leg3, leg4);
        out << "   після SetLegs(" << leg3 << ", " << leg4 << "): " << r.SidesToString() << std::endl;
        out << "   висота до гіпотенузи = " << r.HeightToHypotenuse()
            << ", периметр = " << r.Perimeter() << ", площа = " << r.Area() << std::endl;
        out << "   доступ до методу базового класу: r.GetC() = " << r.GetC() << std::endl;
    }
    out << std::endl << "Кінець програми. Результати збережено в output.txt" << std::endl;
    return 0;
}
