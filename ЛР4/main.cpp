// ЛР4. Перевантаження операторів. Варіант 7 — «Пилосос з регулятором потужності».
// Сценарій з input.txt виконується операторами замість викликів методів.
// Результат — на екран і в output.txt.
#include <windows.h>
#include <fstream>
#include <sstream>
#include <string>
#include "VacuumCleaner.h"
#include "Tee.h"

int main() {
    SetConsoleOutputCP(CP_UTF8);
    std::ifstream in("input.txt");
    Tee out("output.txt");
    if (!in) { out << "Не вдалося відкрити input.txt" << std::endl; return 1; }

    int p; double d;
    in >> p >> d;                     // перший рядок: потужність і початковий об'єм пилу
    VacuumCleaner v(p, d);
    out << "ЛР4 — оператори класу «Пилосос» (варіант 7)" << std::endl;
    out << "Початковий стан:   " << v << std::endl;

    std::string line;
    std::getline(in, line);
    while (std::getline(in, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::istringstream cmd(line);
        std::string op;
        cmd >> op;
        if (op == "v=true")       { v = true;  out << "v = true;          "; }
        else if (op == "v=false") { v = false; out << "v = false;         "; }
        else if (op == "v++") {
            v++;                                  // замість виклику TurnOn()
            out << "v++;               ";
            if (!v.IsMotorOn()) out << "(двигун не запущено) ";
        }
        else if (op == "clean") {                 // clean S k — задати площу та коефіцієнт
            double s, k; cmd >> s >> k;
            v.SetCleaning(s, k);
            out << "SetCleaning(" << s << ", " << k << ") — очікуваний пил " << s * k << " л" << std::endl;
            continue;
        }
        else if (op == "v--")     { v--; out << "v--;               "; }
        else if (op == "--v")     { --v; out << "--v;               "; }
        else if (op == "demo") {                  // демонстрація: результат v++ — попередній стан
            VacuumCleaner old = v++;
            out << "old = v++;  old -> " << old << std::endl
                << "                   v   -> " << v << std::endl;
            continue;
        }
        else { out << "невідома команда: " << line << std::endl; continue; }
        out << v << std::endl;
    }
    out << "Кінець сценарію. Результати збережено в output.txt" << std::endl;
    return 0;
}
