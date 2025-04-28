#include "window.h"

#include <stdexcept>

#include "hook.h"
#include "systray.h"
#include "../app.h"

#define WM_TASKBAR_CREATE RegisterWindowMessage(L"TaskbarCreated")

const LPCWSTR WindowClassName = L"LuluHandler";

void init_window(HINSTANCE hInstance) {
    WNDCLASSEX wcex;
    ZeroMemory(&wcex, sizeof(WNDCLASSEX));
    wcex.cbSize = sizeof(WNDCLASSEX);
    wcex.style = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = wnd_proc;
    wcex.hInstance = hInstance;
    wcex.hIcon = LoadIcon(hInstance, L"IDI_ICON1");
    wcex.lpszClassName = L"LuluHandler";

    if (!RegisterClassEx(&wcex)) {
        const DWORD err = GetLastError();
        printf("RegisterClassEx failed with error: %d\n", err);
        throw std::runtime_error("Failed to register window class");
    }

    hWnd = CreateWindowEx(0, WindowClassName, L"Lulu", 0, 0, 0, 0, 0, nullptr, nullptr, hInstance, nullptr );
    if (!hWnd)
        throw std::runtime_error("Failed to create window");
}

void loop_window() {
    MSG msg;
    while (GetMessage(&msg, hWnd, 0, 0))
    {
        if (msg.message != 0) {
            printf("%d\n", msg.message);
        }
        
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    // TODO RETURN wParam?
}


LRESULT wnd_proc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam) {
    HINSTANCE hInstance = GetModuleHandle(nullptr);

    if (message == WM_TASKBAR_CREATE) {
        init_systray(hInstance, hWnd);
        return 0;
    }

    switch (message) {
        case WM_DESTROY:
            remove_systray();
            uninstall_hooks();
            PostQuitMessage(0);
            break;

        case WM_USER_SHELLICON:
            if (LOWORD(lParam) == WM_RBUTTONDOWN) {
                show_systray_menu(hInstance, hWnd);
            }

            break;

        case WM_COMMAND:
            switch (LOWORD(wParam)) {
                case IDM_CHANGE_POSITION:
                    printf("Change position\n");
                    break;

                case IDM_CHANGE_KEY:
                    printf("Change key\n");
                    break;

                case IDM_CLOSE:
                    PostMessage(hWnd, WM_CLOSE, 0, 0);
                    break;

                default: break;
            }

            break;

        case WM_CLOSE:
            // TODO DestroyWindow ?
            PostMessage(hWnd, WM_DESTROY, 0, 0);
            break;

        default:
            return DefWindowProc(hWnd, message, wParam, lParam);
    }

    return 0;
}