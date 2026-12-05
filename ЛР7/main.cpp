// ЛР7. Створення шаблона класу. Варіант 7 — «Динамічний рядок», параметр шаблону — тип позиції.
// Дані читаються з input.txt; той самий тест виконується для кількох типів позиції.
// Результат — на екран і в output.txt.
#include <windows.h>
#include <fstream>
#include <string>
#include <stdexcept>
#include "Tee.h"
#include "DynString.h"

Tee out("output.txt");

struct TestData {
    std::string text, sub;
    long long pos;
    char newChar;
    long long fillCount;
    char fill;
};

// Шаблон функції: один і той самий тест для будь-якого TPos
template <typename TPos>
void RunTest(const TestData& d) {
    out << "--- DynString<" << TypeName<TPos>() << ">, sizeof(TPos) = " << sizeof(TPos) << " ---" << std::endl;
    DynString<TPos> s(d.text.c_str());
    DynString<TPos> f(static_cast<TPos>(d.fillCount), d.fill);
    DynString<TPos> copy(s);
    TPos pos = static_cast<TPos>(d.pos);

    out << "   s = \"" << s.CStr() << "\" (довжина " << +s.Length() << "),  f = \"" << f.CStr()
        << "\" (довжина " << +f.Length() << ")" << std::endl;
    out << "   s.GetChar(" << +pos << ") = '" << s.GetChar(pos) << "';  ";
    copy.SetChar(pos, d.newChar);
    out << "copy.SetChar(" << +pos << ", '" << d.newChar << "') -> \"" << copy.CStr() << "\"" << std::endl;
    TPos found = s.Find(d.sub.c_str());
    TPos nf = s.Find("xyz");
    TPos bad = static_cast<TPos>(-1);
    out << "   s.Find(\"" << d.sub << "\") = " << +found << ";  s.Find(\"xyz\") = " << +nf
        << (nf == DynString<TPos>::npos ? " (npos)" : "") << ";  позиція " << +bad << " — "
        << (s.InRange(bad) ? "у межах" : "поза межами рядка") << std::endl;
}

int main() {
    SetConsoleOutputCP(CP_UTF8);
    std::ifstream in("input.txt");
    if (!in) { out << "Не вдалося відкрити input.txt" << std::endl; return 1; }

    TestData d;
    std::getline(in, d.text);
    in >> d.pos >> d.newChar >> d.sub >> d.fillCount >> d.fill;
    out << "ЛР7 — шаблон класу DynString<TPos> (варіант 7)" << std::endl;

    RunTest<int>(d);
    RunTest<short>(d);
    RunTest<unsigned>(d);
    RunTest<long long>(d);
    RunTest<unsigned char>(d);

    out << "--- Обмеження типу позиції: рядок із 300 символів у DynString<unsigned char> ---" << std::endl;
    std::string longText(300, 'a');
    try {
        DynString<unsigned char> tooLong(longText.c_str());
        out << "   створено, довжина " << +tooLong.Length() << std::endl;
    } catch (const std::length_error& e) {
        out << "   помилка: " << e.what() << " (максимум " << +std::numeric_limits<unsigned char>::max() << ")" << std::endl;
    }
    out << "Кінець програми. Результати збережено в output.txt" << std::endl;
    return 0;
}
