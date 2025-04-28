#include "input.h"

#include <cstdio>
#include <string>

int last_cursor_x = -1;
int last_cursor_y = -1;

void save_cursor_pos() {
    POINT point;
    if (!GetCursorPos(&point))
        return;

    last_cursor_x = point.x;
    last_cursor_y = point.y;
}

void print_cursor_pos() {
    POINT point;
    if (!GetCursorPos(&point))
        return;
    printf("%d,%d\n", point.x, point.y);
}



void trigger_mouse_move(const int x, const int y) {
    /**INPUT ip;
    ip.type = INPUT_MOUSE;
    ip.mi.time = 0;
    ip.mi.dwExtraInfo = 0;

    ip.mi.dx = x * (65536 / GetSystemMetrics(SM_CXSCREEN));
    ip.mi.dy = y * (65536 / GetSystemMetrics(SM_CYSCREEN));
    ip.mi.dwFlags = MOUSEEVENTF_MOVE | MOUSEEVENTF_ABSOLUTE;
    SendInput(1, &ip, sizeof(INPUT));*/

    SetCursorPos(x, y);
}

void trigger_keyboard_key(const unsigned int scan_code) {
    INPUT ip;
    ip.type = INPUT_KEYBOARD;
    ip.ki.time = 0;
    ip.ki.dwExtraInfo = 0;

    ip.ki.wVk = 0;
    ip.ki.dwFlags = KEYEVENTF_SCANCODE;
    ip.ki.wScan = MapVirtualKey(scan_code, MAPVK_VK_TO_VSC);
    SendInput(1, &ip, sizeof(INPUT));

    ip.ki.dwFlags = KEYEVENTF_KEYUP;
    SendInput(1, &ip, sizeof(INPUT));
}

void trigger_lulu_input() {
  //constexpr long x = 2000 * 0.75; //1500
  //constexpr long y = 800 * 0.75; //600

    constexpr long x = 3383;
    constexpr long y = 973;


    trigger_mouse_move(x, y);
    Sleep(10);
    trigger_keyboard_key(0x45);
    Sleep(10);
}

void restore_cursor_pos() {
    if (last_cursor_x == -1 || last_cursor_y == -1)
        return;

    SetCursorPos(last_cursor_x, last_cursor_y);

}