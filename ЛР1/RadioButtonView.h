// RadioButtonView.h — клас, що інкапсулює елемент інтерфейсу Radio Button
// і дає методи для зміни його розташування та вигляду.
#pragma once
#include <windows.h>
#include <string>

// Варіанти вигляду елемента
enum class RadioLook { Classic, TextLeft, PushLike };

class RadioButtonView {
private:
    HWND hwnd;          // дескриптор елемента керування
    int x, y;           // розташування (лівий верхній кут) у клієнтській області
    int width, height;  // розміри
    RadioLook look;     // поточний вигляд
    bool checked;       // стан вибору
    HFONT font;         // поточний шрифт

    void applyStyle();  // застосовує стиль відповідно до look

public:
    RadioButtonView(HWND parent, int id, const std::wstring& text, int x, int y, int w, int h);
    ~RadioButtonView();

    void MoveTo(int newX, int newY);     // розташування
    void SetLook(RadioLook newLook);     // вигляд
    void SetChecked(bool on);            // стан вибору
    void SetFontSize(int pt);            // розмір шрифту тексту
    void SetText(const std::wstring& text);

    int GetX() const { return x; }
    int GetY() const { return y; }
    RadioLook GetLook() const { return look; }
    bool IsChecked() const { return checked; }
    static const wchar_t* LookName(RadioLook l);
};
