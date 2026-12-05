// ЛР3. Створення конструкторів і деструктора. Варіант 7.
// Завдання 1 — конструктори класу «Пилосос» (з ЛР2).
// Завдання 2 — клас «Динамічний рядок» з усіма видами конструкторів.
// Дані читаються з input.txt, результат — на екран і в output.txt.
#include <windows.h>
#include <fstream>
#include <string>
#include "Tee.h"
#include "VacuumCleaner.h"
#include "DynString.h"

Tee out("output.txt");   // глобальний, щоб повідомлення конструкторів/деструкторів теж ішли у файл

// Передача об'єкта за значенням — неявний виклик конструктора копіювання
static void ShowByValue(VacuumCleaner v) {
    out << "   у функції ShowByValue: " << v.ToString() << std::endl;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    std::ifstream in("input.txt");
    if (!in) { out << "Не вдалося відкрити input.txt" << std::endl; return 1; }

    // ---------------- Завдання 1 ----------------
    std::string nm; int p; double d, s, k;
    in >> nm >> p >> d >> s >> k;          // назва, потужність, пил, площа, коефіцієнт
    out << "ЛР3 — конструктори і деструктор (варіант 7)" << std::endl;
    out << "=== Завдання 1. Конструктори класу VacuumCleaner ===" << std::endl;
    {
        out << "1) Конструктор за замовчуванням:" << std::endl;
        VacuumCleaner a;
        out << "   " << a.ToString() << std::endl;

        out << "2) Конструктор ініціалізації (дані з файлу):" << std::endl;
        VacuumCleaner b(nm, p, d);
        out << "   " << b.ToString() << std::endl;
        b.PlugIn(); b.TurnOn(); b.TurnOff(s, k);
        out << "   після прибирання " << s << " м² (k = " << k << "): " << b.ToString() << std::endl;

        out << "3) Конструктор копіювання (явно):" << std::endl;
        VacuumCleaner c(b);
        out << "   " << c.ToString() << std::endl;
        c.EmptyContainer();
        out << "   копію очищено — оригінал не змінився:" << std::endl
            << "   " << c.ToString() << std::endl << "   " << b.ToString() << std::endl;

        out << "4) Конструктор копіювання (передача за значенням):" << std::endl;
        ShowByValue(b);
        out << "Вихід з блоку — деструктори викликаються у зворотному порядку:" << std::endl;
    }

    // ---------------- Завдання 2 ----------------
    std::string text, sub; size_t n; char fill; size_t pos; char newChar;
    in >> std::ws; std::getline(in, text);   // рядок для конструктора з одним аргументом
    in >> n >> fill;                         // довжина та символ заповнення
    in >> pos >> newChar;                    // позиція і новий символ
    in >> sub;                               // підрядок для пошуку
    out << std::endl << "=== Завдання 2. Клас DynString ===" << std::endl;
    {
        DynString e;                                  // за замовчуванням
        DynString t(text.c_str());                    // один аргумент
        DynString f(n, fill);                         // два аргументи
        DynString c(t);                               // копіювання

        out << "Довжини: e = " << e.Length() << ", t = " << t.Length()
            << ", f = " << f.Length() << ", c = " << c.Length() << std::endl;
        out << "Символ t[" << pos << "] = '" << t.GetChar(pos) << "'" << std::endl;
        c.SetChar(pos, newChar);
        out << "Після c.SetChar(" << pos << ", '" << newChar << "'):" << std::endl
            << "   t = \"" << t.CStr() << "\"" << std::endl
            << "   c = \"" << c.CStr() << "\"   <- змінилась лише копія (глибоке копіювання)" << std::endl;
        out << "Перша позиція \"" << sub << "\" у t: " << t.Find(sub.c_str()) << std::endl;
        out << "Перша позиція \"xyz\" у t: " << t.Find("xyz") << " (не знайдено)" << std::endl;
        out << "Запис за межами рядка (позиція 100): " << (t.SetChar(100, '!') ? "успішно" : "відхилено") << std::endl;
        out << "Вихід з блоку:" << std::endl;
    }
    out << "Кінець програми. Результати збережено в output.txt" << std::endl;
    return 0;
}
