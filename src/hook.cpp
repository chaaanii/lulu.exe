#include "hook.h"

#include <chrono>
#include <stdexcept>
#include <thread>

#include "input.h"

void install_hooks() {
    hMouseHook = SetWindowsHookEx(WH_MOUSE_LL, mouse_proc, nullptr, 0);
    if (!hMouseHook) throw std::runtime_error("Failed to install mouse hook");

    hKeyboardHook = SetWindowsHookEx(WH_KEYBOARD_LL, keyboard_proc, nullptr, 0);
    if (!hKeyboardHook) throw std::runtime_error("Failed to install keyboard hook");
}


LRESULT CALLBACK mouse_proc(INT nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        const auto *pMouse = reinterpret_cast<MSLLHOOKSTRUCT *>(lParam);
        if (wParam == WM_XBUTTONDOWN)
        {
            printf("Mouse XBtn Pressed: %d\n", pMouse->mouseData);

            // TODO FIX LONG PRESS SPAM
            if (pMouse->mouseData == 131072) {
                //print_cursor_pos();
                save_cursor_pos();
                trigger_lulu_input();
                restore_cursor_pos();
            }
        }
    }

    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

LRESULT CALLBACK keyboard_proc(INT nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        const auto *pKeyboard = reinterpret_cast<KBDLLHOOKSTRUCT *>(lParam);

        if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN)
        {
            printf("Key Pressed: %d\n", pKeyboard->vkCode);
        }
    }

    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

void uninstall_hooks() {
    if (!UnhookWindowsHookEx(hMouseHook))
        throw std::runtime_error("Failed to uninstall mouse hook");

    if (!UnhookWindowsHookEx(hKeyboardHook))
        throw std::runtime_error("Failed to uninstall keyboard hook");
}
