#include <cstdio>

#include "hook.h"
#include "window.h"
#include "systray.h"

int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE, PSTR, int) {
    init_window(hInstance);
    init_systray(hInstance, hWnd);

    install_hooks();

    loop_window();
    return 0;
}