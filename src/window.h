#ifndef WINDOW_H
#define WINDOW_H

#include "pch.h"

inline HWND hWnd;

void init_window(HINSTANCE);
void loop_window();

LRESULT wnd_proc(HWND, UINT, WPARAM, LPARAM);

#endif //WINDOW_H
