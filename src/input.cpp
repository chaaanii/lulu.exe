#include "input.h"
#include "SettingsManager.h"

#include <cstdio>
#include <string>
#include <mutex>
#include <thread>
#include <atomic>

std::mutex cursor_mutex;
int last_cursor_x = -1;
int last_cursor_y = -1;

// Variables pour le thread de force du curseur
std::atomic<bool> force_cursor_active{false};
std::atomic<int> force_cursor_x{-1};
std::atomic<int> force_cursor_y{-1};
std::thread cursor_force_thread;

const std::wstring INI_FILE_PATH = GetAppDataPath() + L"\\settings.ini";

void save_cursor_pos() {
    std::lock_guard<std::mutex> lock(cursor_mutex);
    POINT point;
    if (GetCursorPos(&point)) {
        last_cursor_x = point.x;
        last_cursor_y = point.y;
    }
}

void print_cursor_pos() {
    POINT point;
    if (!GetCursorPos(&point))
        return;
    printf("%d,%d\n", point.x, point.y);
}

void trigger_mouse_move(const int x, const int y) {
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

bool LoadPositionFromINI(long& outX, long& outY) {
    EnsureFileExists(INI_FILE_PATH);
    wchar_t buffer[64];
    std::wstring section = L"Position";

    // Lire X
    std::wstring xKey = L"X";
    GetPrivateProfileString(section.c_str(), xKey.c_str(), L"", buffer, 64, INI_FILE_PATH.c_str());
    try {
        outX = std::stol(buffer);
    } catch (...) {
        return false; // Erreur de conversion
    }

    // Lire Y
    std::wstring yKey = L"Y";
    GetPrivateProfileString(section.c_str(), yKey.c_str(), L"", buffer, 64, INI_FILE_PATH.c_str());
    try {
        outY = std::stol(buffer);
    } catch (...) {
        return false;
    }

    return true;
}

void trigger_lulu_input(const std::wstring& key) {
    long x = 0, y = 0;
    if (LoadPositionFromINI(x, y)) {
        trigger_mouse_move(x, y);
        Sleep(10); // Petit délai pour s'assurer que le mouvement est terminé
        
        if (key == L"E") {
            trigger_keyboard_key(0x45); // E
        } else if (key == L"R") {
            trigger_keyboard_key(0x52); // R
        }
    }
}

void cursor_force_worker() {
    while (force_cursor_active.load()) {
        if (force_cursor_x.load() != -1 && force_cursor_y.load() != -1) {
            SetCursorPos(force_cursor_x.load(), force_cursor_y.load());
        }
        Sleep(1); // Force la position toutes les millisecondes
    }
}

void start_cursor_force(int x, int y) {
    force_cursor_x.store(x);
    force_cursor_y.store(y);
    force_cursor_active.store(true);
    
    if (cursor_force_thread.joinable()) {
        cursor_force_thread.join();
    }
    
    cursor_force_thread = std::thread(cursor_force_worker);
}

void stop_cursor_force() {
    force_cursor_active.store(false);
    if (cursor_force_thread.joinable()) {
        cursor_force_thread.join();
    }
}

void restore_cursor_pos() {
    std::lock_guard<std::mutex> lock(cursor_mutex);
    if (last_cursor_x == -1 || last_cursor_y == -1) {
        return;
    }
    SetCursorPos(last_cursor_x, last_cursor_y);
}
