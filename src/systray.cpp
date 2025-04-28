#include "systray.h"

#include <stdexcept>

#include "../app.h"

NOTIFYICONDATA* nid;

void init_systray(HINSTANCE hInstance, HWND hWnd) {
    nid = new NOTIFYICONDATA;
    nid->cbSize = sizeof(NOTIFYICONDATA);
    nid->hWnd = hWnd;
    nid->uID = 100;
    nid->uVersion = NOTIFYICON_VERSION;
    nid->hIcon = LoadIcon(hInstance, L"IDI_ICON1");
    wcscpy_s(nid->szTip, L"Lulu");
    nid->uFlags = NIF_MESSAGE | NIF_ICON | NIF_TIP;
    nid->uCallbackMessage = WM_USER_SHELLICON;

    if (!Shell_NotifyIcon(NIM_ADD, nid))
        throw std::runtime_error("Failed to add systray icon");
}

void remove_systray() {
    Shell_NotifyIcon(NIM_DELETE, nid);
}

void show_systray_menu(HINSTANCE hInstance, HWND hWnd) {
    HMENU hMenu = LoadMenu(hInstance, MAKEINTRESOURCE(IDR_SYSTRAY_MENU));
    if (!hMenu) return;

    HMENU hSubMenu = GetSubMenu(hMenu, 0);
    if (!hSubMenu) {
        DestroyMenu(hMenu);
        return;
    }

    POINT cursor;
    GetCursorPos(&cursor);

    SetForegroundWindow(hWnd);
    TrackPopupMenu(hSubMenu, TPM_LEFTALIGN | TPM_BOTTOMALIGN | TPM_LEFTBUTTON, cursor.x, cursor.y, 0, hWnd, nullptr);
    DestroyMenu(hMenu);
}