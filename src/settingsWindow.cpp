#include <windows.h>
#include <string>
#include "../app.h"
#include "SettingsManager.h"
#include "settingsWindow.h"
#include "hook.h"
#include "keyConfig.h"

#define IDC_BUTTON_E_KEY     101
#define IDC_BUTTON_R_KEY     102
#define IDC_BUTTON_POS       103
#define IDC_BUTTON_SAVE      105
#define IDC_BUTTON_QUIT      106

bool waitingForSpace = false;

HFONT hFont;
const std::wstring INI_FILE_PATH = GetAppDataPath() + L"\\settings.ini";

void CaptureCursorPosition(HWND hwnd, const std::wstring& filePath) {
    POINT point;
    if (GetCursorPos(&point)) {
        // Convertir les coordonnées en chaîne
        std::wstring xPos = std::to_wstring(point.x);
        std::wstring yPos = std::to_wstring(point.y);

        // Sauvegarder les coordonnées dans le fichier INI
        WritePrivateProfileString(L"Position", L"X", xPos.c_str(), filePath.c_str());
        WritePrivateProfileString(L"Position", L"Y", yPos.c_str(), filePath.c_str());

        // Afficher les coordonnées dans une boîte de message
        std::wstring message = L"Position captured: X=" + xPos + L", Y=" + yPos;
        MessageBoxW(hwnd, message.c_str(), L"Position Captured", MB_OK);
    }
}

LRESULT CALLBACK SettingsWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    std::wstring buttonIDStr;  // Déclare la variable avant le switch
    switch (uMsg) {
        case WM_DESTROY:
            // Sauvegarder les paramètres dans le fichier INI avant de quitter
            SaveSettingsToINI(INI_FILE_PATH, hButtons, 2);
            // Sauvegarder la configuration des touches
            g_KeyConfig.SaveConfig();
            PostQuitMessage(0);
            return 0;

        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            // Dessiner le fond de la fenêtre
            RECT rect;
            GetClientRect(hwnd, &rect);
            FillRect(hdc, &rect, (HBRUSH)(COLOR_WINDOW + 1));
            EndPaint(hwnd, &ps);
            return 0;
        }

        case WM_DRAWITEM: {
            LPDRAWITEMSTRUCT dis = (LPDRAWITEMSTRUCT)lParam;

            // Choix des couleurs
            COLORREF bgColor = RGB(240, 240, 240);
            COLORREF borderColor = RGB(200, 200, 200);
            COLORREF textColor = RGB(30, 30, 30);

            if (dis->itemState & ODS_SELECTED) {
                bgColor = RGB(200, 200, 255); // effet appuyé
            }

            // Dessiner le fond du bouton
            HBRUSH bgBrush = CreateSolidBrush(bgColor);
            FillRect(dis->hDC, &dis->rcItem, bgBrush);
            DeleteObject(bgBrush);

            // Dessiner la bordure
            FrameRect(dis->hDC, &dis->rcItem, GetSysColorBrush(COLOR_ACTIVEBORDER));

            // Dessiner le texte
            SetBkMode(dis->hDC, TRANSPARENT);
            SetTextColor(dis->hDC, textColor);
            SelectObject(dis->hDC, hFont);

            wchar_t buffer[64];
            GetWindowText(dis->hwndItem, buffer, 64);

            // Dessiner le texte du bouton
            DrawText(dis->hDC, buffer, -1, &dis->rcItem, DT_CENTER | DT_VCENTER | DT_SINGLELINE);

            return TRUE;
        }

        case WM_CTLCOLORSTATIC: {
            HDC hdcStatic = (HDC)wParam;
            SetTextColor(hdcStatic, RGB(48, 34, 56));
            SetBkMode(hdcStatic, TRANSPARENT);
            return (INT_PTR)GetStockObject(NULL_BRUSH);
        }

        case WM_COMMAND:
            switch (LOWORD(wParam)) {
                case IDC_BUTTON_E_KEY:
                case IDC_BUTTON_R_KEY:
                    waitingForKey = true;
                    targetButtonID = LOWORD(wParam);
                    SetWindowText(GetDlgItem(hwnd, targetButtonID), L"...");
                    InvalidateRect(GetDlgItem(hwnd, targetButtonID), NULL, TRUE);
                    UpdateWindow(GetDlgItem(hwnd, targetButtonID));
                    // Force la fenêtre principale à prendre le focus
                    SetFocus(hwnd);
                    break;
                case IDC_BUTTON_POS:
                    MessageBoxW(hwnd, L"Place your cursor at the desired position and press the space bar.", L"Capture Position", MB_OK);
                    waitingForSpace = true;
                    break;    
                case IDC_BUTTON_SAVE:
                    // Sauvegarder les paramètres dans le fichier INI
                    SaveSettingsToINI(INI_FILE_PATH, hButtons, 2);
                    break;
                case IDC_BUTTON_QUIT:
                    DestroyWindow(hwnd);
                    break;
            }
            break;

        case WM_KEYDOWN:
            if (waitingForKey && targetButtonID != 0) {
                // Convertir la touche en chaîne et l'afficher sur le bouton
                wchar_t keyName[32];
                if (GetKeyNameText((LONG)(lParam), keyName, 32) > 0) {
                    // Créer une touche configurée
                    ConfiguredKey newKey(KeyType::KEYBOARD_KEY, (int)wParam, std::wstring(keyName));
                    
                    // Sauvegarder la configuration
                    if (targetButtonID == IDC_BUTTON_E_KEY) {
                        g_KeyConfig.SetKey(L"E", newKey);
                    } else if (targetButtonID == IDC_BUTTON_R_KEY) {
                        g_KeyConfig.SetKey(L"R", newKey);
                    }
                    
                    // Afficher le nom de la touche sur le bouton
                    SetWindowText(GetDlgItem(hwnd, targetButtonID), keyName);
                    InvalidateRect(GetDlgItem(hwnd, targetButtonID), NULL, TRUE);
                    UpdateWindow(GetDlgItem(hwnd, targetButtonID));
                } 

                waitingForKey = false;
                targetButtonID = 0;
            } else if (waitingForSpace && wParam == VK_SPACE) {
                CaptureCursorPosition(hwnd, INI_FILE_PATH);
                waitingForSpace = false;
            }
            break;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

void ShowSettingsWindow(HINSTANCE hInstance) {
    const wchar_t CLASS_NAME[] = L"SettingsWindow";

    WNDCLASS wc = { };
    wc.lpfnWndProc = SettingsWindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hIcon = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_APP_ICON));

    RegisterClass(&wc);

    HWND hwnd = CreateWindowEx(
        0,
        CLASS_NAME,
        L"Settings",
        WS_OVERLAPPED | WS_SYSMENU | WS_CAPTION | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 410, 280,
        NULL,
        NULL,
        hInstance,
        NULL
    );

    hFont = CreateFont(
        18, 0, 0, 0, FW_SEMIBOLD, FALSE, FALSE, FALSE,
        ANSI_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
        CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
        L"Segoe UI"
    );

    if (hwnd == NULL) {
        return;
    }

    HWND hLabelESpell = CreateWindow(L"STATIC", L"E-Spell:", WS_VISIBLE | WS_CHILD,
        20, 40, 60, 20, hwnd, NULL, hInstance, NULL);
    SendMessage(hLabelESpell, WM_SETFONT, (WPARAM)hFont, TRUE);

    hButtons[0] = CreateWindow(L"BUTTON", L"Change Key", WS_VISIBLE | WS_CHILD | BS_OWNERDRAW,
        80, 35, 100, 30, hwnd, (HMENU)IDC_BUTTON_E_KEY, hInstance, NULL);

    // Ligne R-Spell
    HWND hLabelRSpell = CreateWindow(L"STATIC", L"R-Spell:", WS_VISIBLE | WS_CHILD,
        200, 40, 60, 20, hwnd, NULL, hInstance, NULL);
    SendMessage(hLabelRSpell, WM_SETFONT, (WPARAM)hFont, TRUE);

    hButtons[1] = CreateWindow(L"BUTTON", L"Change Key", WS_VISIBLE | WS_CHILD | BS_OWNERDRAW,
        260, 35, 100, 30, hwnd, (HMENU)IDC_BUTTON_R_KEY, hInstance, NULL);

    // Séparateur
    CreateWindow(L"STATIC", NULL, WS_VISIBLE | WS_CHILD | SS_ETCHEDHORZ,
        20, 160, 350, 2, hwnd, NULL, hInstance, NULL);

    // Bouton Change Position
    hButtons[2] = CreateWindow(L"BUTTON", L"Change Position", WS_VISIBLE | WS_CHILD | BS_OWNERDRAW,
        130, 105, 140, 30, hwnd, (HMENU)IDC_BUTTON_POS, hInstance, NULL);

    // Boutons Save & Quit
    hButtons[3] = CreateWindow(L"BUTTON", L"Save", WS_VISIBLE | WS_CHILD | BS_OWNERDRAW,
        100, 180, 80, 30, hwnd, (HMENU)IDC_BUTTON_SAVE, hInstance, NULL);

    hButtons[4] = CreateWindow(L"BUTTON", L"Quit", WS_VISIBLE | WS_CHILD | BS_OWNERDRAW,
        220, 180, 80, 30, hwnd, (HMENU)IDC_BUTTON_QUIT, hInstance, NULL);

    // Charger les paramètres depuis le fichier INI après la création des boutons
    LoadSettingsFromINI(INI_FILE_PATH, hButtons, 2);
    
    // Charger et afficher les touches configurées
    ConfiguredKey eKey = g_KeyConfig.GetKey(L"E");
    ConfiguredKey rKey = g_KeyConfig.GetKey(L"R");
    
    SetWindowText(hButtons[0], eKey.displayName.c_str());
    SetWindowText(hButtons[1], rKey.displayName.c_str());

    ShowWindow(hwnd, 1);
    UpdateWindow(hwnd);

    MSG msg = { };
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}

 