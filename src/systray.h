#ifndef SYSTRAY_H
#define SYSTRAY_H

#include "pch.h"

#define	WM_USER_SHELLICON (WM_USER + 1)

void init_systray(HINSTANCE, HWND);
void remove_systray();
void show_systray_menu(HINSTANCE, HWND);

#endif //SYSTRAY_H
