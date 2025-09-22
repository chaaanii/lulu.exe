#ifndef HOOK_H
#define HOOK_H

#include "pch.h"

inline HHOOK hMouseHook;
inline HHOOK hKeyboardHook;

extern bool waitingForKey;
extern int targetButtonID;
extern HWND hButtons[6];

void install_hooks();
void uninstall_hooks();

LRESULT CALLBACK mouse_proc(INT, WPARAM, LPARAM);
LRESULT CALLBACK keyboard_proc(INT, WPARAM, LPARAM);

#endif //HOOK_H
