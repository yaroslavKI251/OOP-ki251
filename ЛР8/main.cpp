// ЛР8. Реалізація перехоплення виключень. Варіант 7 — «Пилосос», виключення
// «Переповнення контейнера пилу». Сценарій читається з input.txt, кожна команда
// виконується в блоці try; результати — на екран і в output.txt.
#include <windows.h>
#include <fstream>
#include <sstream>
#include <string>
#include <stdexcept>
#include <iomanip>
#include "Tee.h"
#include "VacuumCleaner.h"

int main() {
    SetConsoleOutputCP(CP_UTF8);
    std::ifstream in("input.txt");
    Tee out("output.txt");
    if (!in) { out << "Не вдалося відкрити input.txt" << std::endl; return 1; }
    out << std::fixed << std::setprecision(2);
    out << "ЛР8 — виключення класу «Пилосос» (варіант 7)" << std::endl;

    // 1) Помилка вже в конструкторі
    int p; double d;
    in >> p >> d;                                  // перший рядок — свідомо некоректні дані
    out << "Створення VacuumCleaner(" << p << ", " << d << "):" << std::endl;
    try {
        VacuumCleaner bad(p, d);
        out << "   створено " << bad << std::endl;
    } catch (const std::invalid_argument& e) {
        out << "   std::invalid_argument: " << e.what() << std::endl;
    }

    in >> p >> d;                                  // другий рядок — коректні дані
    VacuumCleaner v(p, d);
    out << "Створено VacuumCleaner(" << p << ", " << d << "): " << v << std::endl;

    // 2) Сценарій команд
    std::string line;
    std::getline(in, line);
    int overflowCount = 0;
    while (std::getline(in, line)) {
        if (line.empty() || line[0] == '#') continue;
        std::istringstream cmd(line);
        std::string op;
        cmd >> op;
        out << "> " << line << std::endl;
        try {
            if (op == "plug")        v.PlugIn();
            else if (op == "unplug") v.Unplug();
            else if (op == "on")     v.TurnOn();
            else if (op == "off")    { double s, k; cmd >> s >> k; v.TurnOff(s, k); }
            else if (op == "empty")  v.EmptyContainer();
            else if (op == "power")  { int w; cmd >> w; v.SetPower(w); }
            else throw std::runtime_error("невідома команда «" + op + "»");
            out << "   OK " << v << std::endl;
        }
        catch (const DustOverflowException& e) {          // власне виключення — перехоплюється першим
            ++overflowCount;
            out << "   !!! DustOverflowException: " << e.what() << std::endl;
            out << "       пил у контейнері: " << e.GetDust() << " л, втрачено: " << e.GetLost()
                << " л — потрібно очистити контейнер (команда empty)" << std::endl;
            out << "   " << v << std::endl;
        }
        catch (const std::out_of_range& e) {
            out << "   std::out_of_range: " << e.what() << std::endl;
        }
        catch (const std::logic_error& e) {
            out << "   std::logic_error: " << e.what() << std::endl;
        }
        catch (const std::exception& e) {                 // будь-яке інше стандартне виключення
            out << "   std::exception: " << e.what() << std::endl;
        }
    }
    out << "Перехоплено переповнень контейнера: " << overflowCount << std::endl;
    out << "Кінець програми. Результати збережено в output.txt" << std::endl;
    return 0;
}
