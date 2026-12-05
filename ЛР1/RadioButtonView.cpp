// RadioButtonView.cpp — реалізація методів класу RadioButtonView
#include "RadioButtonView.h"

RadioButtonView::RadioButtonView(HWND parent, int id, const std::wstring& text, int x0, int y0, int w, int h)
    : x(x0), y(y0), width(w), height(h), look(RadioLook::Classic), checked(false), font(nullptr) {
    hwnd = CreateWindowW(L"BUTTON", text.c_str(),
                         WS_CHILD | WS_VISIBLE | BS_RADIOBUTTON,
                         x, y, width, height, parent, (HMENU)(INT_PTR)id,
                         GetModuleHandleW(nullptr), nullptr);
    SetFontSize(11);
}

RadioButtonView::~RadioButtonView() {
    if (font) DeleteObject(font);
}

void RadioButtonView::MoveTo(int newX, int newY) {
    x = newX;
    y = newY;
    MoveWindow(hwnd, x, y, width, height, TRUE);
}

void RadioButtonView::applyStyle() {
    LONG_PTR style = WS_CHILD | WS_VISIBLE | BS_RADIOBUTTON;
    if (look == RadioLook::TextLeft) style |= BS_LEFTTEXT | BS_RIGHT;
    if (look == RadioLook::PushLike) style |= BS_PUSHLIKE;
    SetWindowLongPtrW(hwnd, GWL_STYLE, style);
    SetWindowPos(hwnd, nullptr, 0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOZORDER | SWP_FRAMECHANGED);
    SendMessageW(hwnd, BM_SETCHECK, checked ? BST_CHECKED : BST_UNCHECKED, 0);
    InvalidateRect(hwnd, nullptr, TRUE);
}

void RadioButtonView::SetLook(RadioLook newLook) {
    look = newLook;
    applyStyle();
}

void RadioButtonView::SetChecked(bool on) {
    checked = on;
    SendMessageW(hwnd, BM_SETCHECK, on ? BST_CHECKED : BST_UNCHECKED, 0);
}

void RadioButtonView::SetFontSize(int pt) {
    HDC dc = GetDC(hwnd);
    int h = -MulDiv(pt, GetDeviceCaps(dc, LOGPIXELSY), 72);
    ReleaseDC(hwnd, dc);
    HFONT f = CreateFontW(h, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE, DEFAULT_CHARSET,
                          OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY,
                          DEFAULT_PITCH | FF_SWISS, L"Segoe UI");
    SendMessageW(hwnd, WM_SETFONT, (WPARAM)f, TRUE);
    if (font) DeleteObject(font);
    font = f;
}

void RadioButtonView::SetText(const std::wstring& text) {
    SetWindowTextW(hwnd, text.c_str());
}

const wchar_t* RadioButtonView::LookName(RadioLook l) {
    switch (l) {
        case RadioLook::Classic:  return L"класичний (кружечок ліворуч)";
        case RadioLook::TextLeft: return L"текст ліворуч, кружечок праворуч";
        case RadioLook::PushLike: return L"у вигляді кнопки (PushLike)";
    }
    return L"?";
}
