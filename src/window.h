#ifndef WINDOW_H
#define WINDOW_H

#include "pch.h"

inline HWND hWnd;

extern HHOOK hKeyboardHook;

void init_window(HINSTANCE);
void loop_window();

LRESULT wnd_proc(HWND, UINT, WPARAM, LPARAM);

#endif //WINDOW_H
