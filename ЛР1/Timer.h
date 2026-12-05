// Timer.h — клас-обгортка над таймером Windows (аналог компонента TTimer).
// Властивості: Interval (мс), Enabled; подія OnTimer викликається періодично.
#pragma once
#include <windows.h>
#include <functional>
#include <map>

class Timer {
private:
    HWND owner;                       // вікно, якому надходять повідомлення WM_TIMER
    UINT_PTR id;                      // ідентифікатор таймера
    UINT interval;                    // період спрацювання, мс
    bool enabled;                     // чи працює таймер
    std::function<void()> handler;    // обробник події OnTimer
    int ticks;                        // скільки разів спрацював

    static std::map<UINT_PTR, Timer*>& registry() {   // таблиця id -> об'єкт
        static std::map<UINT_PTR, Timer*> r;
        return r;
    }

public:
    Timer(HWND wnd, UINT_PTR timerId, UINT ms)
        : owner(wnd), id(timerId), interval(ms), enabled(false), ticks(0) {
        registry()[id] = this;
    }
    ~Timer() { SetEnabled(false); registry().erase(id); }

    void SetInterval(UINT ms) {           // зміна періоду «на льоту»
        interval = ms;
        if (enabled) SetTimer(owner, id, interval, nullptr);
    }
    UINT GetInterval() const { return interval; }

    void SetEnabled(bool on) {            // запуск / зупинка
        if (on && !enabled) SetTimer(owner, id, interval, nullptr);
        if (!on && enabled) KillTimer(owner, id);
        enabled = on;
    }
    bool GetEnabled() const { return enabled; }
    int GetTicks() const { return ticks; }

    void OnTimer(std::function<void()> f) { handler = std::move(f); }

    // Викликається з віконної процедури при отриманні WM_TIMER
    static bool Dispatch(UINT_PTR timerId) {
        auto it = registry().find(timerId);
        if (it == registry().end()) return false;
        Timer* t = it->second;
        t->ticks++;
        if (t->handler) t->handler();
        return true;
    }
};
