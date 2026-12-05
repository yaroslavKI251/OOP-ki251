// ЛР1. Взаємодія з об'єктом графічного інтерфейсу на основі класу таймера.
// Варіант 7: Radio Button — розташування та вигляд елемента.
// Три об'єкти класу Timer періодично змінюють три властивості перемикача:
//   1) розташування (рух по вікну з відбиттям від країв);
//   2) вигляд (класичний / текст ліворуч / у вигляді кнопки);
//   3) стан вибору та розмір шрифту тексту.
// Параметри читаються з файлу config.txt, усі зміни записуються у файл log.txt.
#include <windows.h>
#include <fstream>
#include <sstream>
#include <string>
#include <map>
#include <memory>
#include "Timer.h"
#include "RadioButtonView.h"

// ---------- налаштування з файлу ----------
struct Config {
    UINT moveInterval = 150, lookInterval = 1500, checkInterval = 700;
    int stepX = 6, stepY = 4;
    std::wstring text = L"Перемикач";
};

static std::wstring Utf8ToW(const std::string& s) {
    int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), nullptr, 0);
    std::wstring w(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), (int)s.size(), &w[0], n);
    return w;
}
static std::string WToUtf8(const std::wstring& w) {
    int n = WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), nullptr, 0, nullptr, nullptr);
    std::string s(n, '\0');
    WideCharToMultiByte(CP_UTF8, 0, w.c_str(), (int)w.size(), &s[0], n, nullptr, nullptr);
    return s;
}

static Config LoadConfig(const char* path) {
    Config c;
    std::ifstream in(path);
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty() || line[0] == '#') continue;
        auto p = line.find('=');
        if (p == std::string::npos) continue;
        std::string key = line.substr(0, p), val = line.substr(p + 1);
        if (key == "move_interval")  c.moveInterval = std::stoi(val);
        if (key == "look_interval")  c.lookInterval = std::stoi(val);
        if (key == "check_interval") c.checkInterval = std::stoi(val);
        if (key == "step_x") c.stepX = std::stoi(val);
        if (key == "step_y") c.stepY = std::stoi(val);
        if (key == "text")   c.text = Utf8ToW(val);
    }
    return c;
}

// ---------- глобальний стан програми ----------
static Config cfg;
static std::unique_ptr<RadioButtonView> radio;
static std::unique_ptr<Timer> tMove, tLook, tCheck;
static HWND hStatus;
static std::ofstream logFile;
static int dx, dy, fontSize = 11, lookIndex = 0;
static const int RB_W = 280, RB_H = 44, AREA_W = 640, AREA_H = 300;
static HFONT statusFont;

static void Log(const std::wstring& msg) {
    SYSTEMTIME t; GetLocalTime(&t);
    wchar_t stamp[32];
    swprintf(stamp, 32, L"[%02d:%02d:%02d.%03d] ", t.wHour, t.wMinute, t.wSecond, t.wMilliseconds);
    logFile << WToUtf8(stamp + msg) << "\n";
    logFile.flush();
}

static void UpdateStatus() {
    wchar_t buf[256];
    swprintf(buf, 256, L"Таймер 1 — розташування: x = %d, y = %d\r\nТаймер 2 — вигляд: %ls\r\nТаймер 3 — вибрано: %ls, шрифт: %d pt",
             radio->GetX(), radio->GetY(), RadioButtonView::LookName(radio->GetLook()),
             radio->IsChecked() ? L"так" : L"ні", fontSize);
    SetWindowTextW(hStatus, buf);
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE: {
        hStatus = CreateWindowW(L"STATIC", L"", WS_CHILD | WS_VISIBLE | SS_LEFT,
                                10, AREA_H + 12, AREA_W, 66, hwnd, nullptr, nullptr, nullptr);
        statusFont = CreateFontW(-15, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                                 OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                                 DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
        SendMessageW(hStatus, WM_SETFONT, (WPARAM)statusFont, TRUE);
        radio.reset(new RadioButtonView(hwnd, 101, cfg.text, 20, 20, RB_W, RB_H));
        dx = cfg.stepX; dy = cfg.stepY;

        // Таймер 1: розташування
        tMove.reset(new Timer(hwnd, 1, cfg.moveInterval));
        tMove->OnTimer([] {
            int nx = radio->GetX() + dx, ny = radio->GetY() + dy;
            if (nx < 10 || nx + RB_W > AREA_W) { dx = -dx; nx = radio->GetX() + dx; }
            if (ny < 10 || ny + RB_H > AREA_H) { dy = -dy; ny = radio->GetY() + dy; }
            radio->MoveTo(nx, ny);
            if (tMove->GetTicks() % 10 == 0)
                Log(L"Timer1: розташування -> (" + std::to_wstring(nx) + L", " + std::to_wstring(ny) + L")");
            UpdateStatus();
        });
        // Таймер 2: вигляд елемента
        tLook.reset(new Timer(hwnd, 2, cfg.lookInterval));
        tLook->OnTimer([] {
            lookIndex = (lookIndex + 1) % 3;
            radio->SetLook(static_cast<RadioLook>(lookIndex));
            Log(std::wstring(L"Timer2: вигляд -> ") + RadioButtonView::LookName(radio->GetLook()));
            UpdateStatus();
        });
        // Таймер 3: стан вибору та розмір шрифту
        tCheck.reset(new Timer(hwnd, 3, cfg.checkInterval));
        tCheck->OnTimer([] {
            radio->SetChecked(!radio->IsChecked());
            fontSize = (fontSize >= 16) ? 10 : fontSize + 2;
            radio->SetFontSize(fontSize);
            Log(std::wstring(L"Timer3: вибрано = ") + (radio->IsChecked() ? L"так" : L"ні") +
                L", шрифт = " + std::to_wstring(fontSize) + L" pt");
            UpdateStatus();
        });
        tMove->SetEnabled(true);
        tLook->SetEnabled(true);
        tCheck->SetEnabled(true);
        Log(L"Старт: інтервали таймерів " + std::to_wstring(cfg.moveInterval) + L" / " +
            std::to_wstring(cfg.lookInterval) + L" / " + std::to_wstring(cfg.checkInterval) + L" мс");
        UpdateStatus();
        return 0;
    }
    case WM_TIMER:
        Timer::Dispatch(wp);
        return 0;
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC dc = BeginPaint(hwnd, &ps);
        RECT r = {8, 8, AREA_W + 2, AREA_H + 2};
        FrameRect(dc, &r, (HBRUSH)GetStockObject(GRAY_BRUSH));
        EndPaint(hwnd, &ps);
        return 0;
    }
    case WM_DESTROY:
        tMove->SetEnabled(false); tLook->SetEnabled(false); tCheck->SetEnabled(false);
        Log(L"Завершення: спрацювань таймерів " + std::to_wstring(tMove->GetTicks()) + L" / " +
            std::to_wstring(tLook->GetTicks()) + L" / " + std::to_wstring(tCheck->GetTicks()));
        DeleteObject(statusFont);
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

int WINAPI wWinMain(HINSTANCE hInst, HINSTANCE, PWSTR, int nShow) {
    cfg = LoadConfig("config.txt");
    logFile.open("log.txt", std::ios::out | std::ios::trunc);

    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);
    wc.lpszClassName = L"Lab1TimerWindow";
    RegisterClassW(&wc);

    HWND hwnd = CreateWindowW(L"Lab1TimerWindow", L"ЛР1 — Radio Button і таймери (варіант 7)",
                              WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
                              CW_USEDEFAULT, CW_USEDEFAULT, AREA_W + 30, AREA_H + 125,
                              nullptr, nullptr, hInst, nullptr);
    ShowWindow(hwnd, nShow);

    MSG m;
    while (GetMessageW(&m, nullptr, 0, 0)) {
        TranslateMessage(&m);
        DispatchMessageW(&m);
    }
    return 0;
}
