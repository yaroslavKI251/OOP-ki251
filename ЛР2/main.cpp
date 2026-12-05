// ЛР2. Проектування та реалізація класу. Варіант 7 — «Пилосос з регулятором потужності».
// Програма читає початкові параметри і сценарій команд з input.txt,
// виконує їх над об'єктом класу VacuumCleaner і виводить результат на екран та в output.txt.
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

    VacuumCleaner vc;                       // об'єкт класу
    std::string line;
    int step = 0;
    out << "ЛР2 — клас «Пилосос з регулятором потужності» (варіант 7)" << std::endl;

    while (std::getline(in, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::istringstream cmd(line);
        std::string op;
        cmd >> op;
        out << ++step << ") " << line << "  ->  ";

        if (op == "init") {                       // init <потужність> <пил>
            int p; double d; cmd >> p >> d;
            vc.Init(p, d);
            out << "Ініціалізовано." << std::endl;
        } else if (op == "plug") {
            vc.PlugIn();
            out << "Пилосос увімкнено в мережу." << std::endl;
        } else if (op == "unplug") {
            vc.Unplug();
            out << "Пилосос вимкнено з мережі." << std::endl;
        } else if (op == "on") {
            bool ok = vc.TurnOn();
            if (ok)                         out << "Двигун запущено." << std::endl;
            else if (!vc.IsMainsOn())       out << "Двигун не запущено: немає живлення." << std::endl;
            else                            out << "Двигун НЕ запущено: контейнер заповнено на 100 %." << std::endl;
        } else if (op == "off") {                 // off <S, м²> <k, л/м²>
            double s, k; cmd >> s >> k;
            bool was = vc.IsMotorOn();
            vc.TurnOff(s, k);
            if (was) out << "Двигун зупинено, зібрано пилу V = " << s << " · " << k << " = " << s * k << " л." << std::endl;
            else     out << "Двигун і так не працював." << std::endl;
        } else if (op == "power") {
            int p; cmd >> p;
            if (vc.SetPower(p)) out << "Потужність встановлено: " << p << " Вт." << std::endl;
            else out << "Помилка: потужність має бути в межах " << VacuumCleaner::MIN_POWER
                     << "…" << VacuumCleaner::MAX_POWER << " Вт." << std::endl;
        } else if (op == "empty") {
            vc.EmptyContainer();
            out << "Контейнер очищено." << std::endl;
        } else {
            out << "Невідома команда." << std::endl;
            continue;
        }
        out << "   [" << vc.ToString() << "]" << std::endl;
    }
    out << "Кінець сценарію. Результати збережено в output.txt" << std::endl;
    return 0;
}
