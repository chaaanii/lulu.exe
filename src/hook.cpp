#include "hook.h"

#include <chrono>
#include <stdexcept>
#include <thread>

#include "input.h"
#include "keyConfig.h"

void install_hooks() {
    hMouseHook = SetWindowsHookEx(WH_MOUSE_LL, mouse_proc, nullptr, 0);
    if (!hMouseHook) throw std::runtime_error("Failed to install mouse hook");

    hKeyboardHook = SetWindowsHookEx(WH_KEYBOARD_LL, keyboard_proc, nullptr, 0);
    if (!hKeyboardHook) throw std::runtime_error("Failed to install keyboard hook");
}

bool waitingForKey = false;
int targetButtonID = 0;
HWND hButtons[6];

bool ignore_mouse_input = false;
bool wait = false;
bool macro_executing = false;

LRESULT CALLBACK mouse_proc(int nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        if (ignore_mouse_input || macro_executing) {
            return 1; // Bloque le passage de l'événement
        }
        
        // Bloquer aussi les événements de mouvement pendant l'exécution
        if (macro_executing && (wParam == WM_MOUSEMOVE || wParam == WM_MOUSELEAVE || wParam == WM_MOUSEHOVER)) {
            return 1;
        }
        
        // (position_locked) supprimé: on utilise désormais BlockInput pour figer les entrées

        MSLLHOOKSTRUCT* pMouse = reinterpret_cast<MSLLHOOKSTRUCT*>(lParam);

        if (waitingForKey && targetButtonID != 0) {
            std::wstring buttonLabel;

            switch (wParam) {
                case WM_LBUTTONDOWN: buttonLabel = L"Left Click"; break;
                case WM_RBUTTONDOWN: buttonLabel = L"Right Click"; break;
                case WM_MBUTTONDOWN: buttonLabel = L"Middle Click"; break;
                case WM_XBUTTONDOWN:
                    if (HIWORD(pMouse->mouseData) == XBUTTON1)
                        buttonLabel = L"Button 5";
                    else if (HIWORD(pMouse->mouseData) == XBUTTON2)
                        buttonLabel = L"Button 4";
                    break;
            }

            if (!buttonLabel.empty()) {
                // Créer une touche configurée pour le bouton souris
                ConfiguredKey newKey(KeyType::MOUSE_BUTTON, (int)pMouse->mouseData, buttonLabel);
                
                // Sauvegarder la configuration
                if (targetButtonID == 101) { // IDC_BUTTON_E_KEY
                    g_KeyConfig.SetKey(L"E", newKey);
                } else if (targetButtonID == 102) { // IDC_BUTTON_R_KEY
                    g_KeyConfig.SetKey(L"R", newKey);
                }
                
                SetWindowText(hButtons[targetButtonID == 101 ? 0 : 1], buttonLabel.c_str());
                waitingForKey = false;
                targetButtonID = 0;
                return 1;
            }
        }

        // Macro normale - Détection des touches configurées
        if (!macro_executing) {
            bool shouldTriggerE = false;
            bool shouldTriggerR = false;
            
            // Vérifier les boutons souris configurés
            if (wParam == WM_XBUTTONDOWN) {
                if (pMouse->mouseData == g_EKey.keyCode && g_EKey.type == KeyType::MOUSE_BUTTON) {
                    shouldTriggerE = true;
                } else if (pMouse->mouseData == g_RKey.keyCode && g_RKey.type == KeyType::MOUSE_BUTTON) {
                    shouldTriggerR = true;
                }
            }
            
            // Vérifier les clics souris configurés
            if (wParam == WM_LBUTTONDOWN && g_EKey.type == KeyType::MOUSE_BUTTON && g_EKey.keyCode == 1) {
                shouldTriggerE = true;
            } else if (wParam == WM_LBUTTONDOWN && g_RKey.type == KeyType::MOUSE_BUTTON && g_RKey.keyCode == 1) {
                shouldTriggerR = true;
            } else if (wParam == WM_RBUTTONDOWN && g_EKey.type == KeyType::MOUSE_BUTTON && g_EKey.keyCode == 2) {
                shouldTriggerE = true;
            } else if (wParam == WM_RBUTTONDOWN && g_RKey.type == KeyType::MOUSE_BUTTON && g_RKey.keyCode == 2) {
                shouldTriggerR = true;
            } else if (wParam == WM_MBUTTONDOWN && g_EKey.type == KeyType::MOUSE_BUTTON && g_EKey.keyCode == 4) {
                shouldTriggerE = true;
            } else if (wParam == WM_MBUTTONDOWN && g_RKey.type == KeyType::MOUSE_BUTTON && g_RKey.keyCode == 4) {
                shouldTriggerR = true;
            }
            
            if (shouldTriggerE || shouldTriggerR) {
                macro_executing = true;
                ignore_mouse_input = true;

                // Sauvegarder la position courante
                save_cursor_pos();

                // Démarrer le thread de force du curseur
                start_cursor_force(last_cursor_x, last_cursor_y);

                // Geler toutes les entrées utilisateur pendant la macro
                BlockInput(TRUE);

                // Exécuter la macro (E ou R)
                if (shouldTriggerE) {
                    trigger_lulu_input(L"E");
                } else {
                    trigger_lulu_input(L"R");
                }

                // Dégeler les entrées
                BlockInput(FALSE);

                // Arrêter le thread de force du curseur
                stop_cursor_force();

                // Restaurer la position finale
                restore_cursor_pos();

                // Désactiver les protections
                ignore_mouse_input = false;
                macro_executing = false;
            }
        }
    }

    return CallNextHookEx(nullptr, nCode, wParam, lParam);
}

LRESULT CALLBACK keyboard_proc(INT nCode, WPARAM wParam, LPARAM lParam) {
    if (nCode == HC_ACTION) {
        const auto *pKeyboard = reinterpret_cast<KBDLLHOOKSTRUCT *>(lParam);

        if (wParam == WM_KEYDOWN || wParam == WM_SYSKEYDOWN) {
            // Vérifier si c'est une touche configurée pour déclencher une macro
            if (!macro_executing) {
                bool shouldTriggerE = false;
                bool shouldTriggerR = false;
                
                // Vérifier les touches clavier configurées
                if (g_EKey.type == KeyType::KEYBOARD_KEY && pKeyboard->vkCode == g_EKey.keyCode) {
                    shouldTriggerE = true;
                } else if (g_RKey.type == KeyType::KEYBOARD_KEY && pKeyboard->vkCode == g_RKey.keyCode) {
                    shouldTriggerR = true;
                }
                
                if (shouldTriggerE || shouldTriggerR) {
                    macro_executing = true;
                    ignore_mouse_input = true;

                    // Sauvegarder la position courante
                    save_cursor_pos();

                    // Démarrer le thread de force du curseur
                    start_cursor_force(last_cursor_x, last_cursor_y);

                    // Geler toutes les entrées utilisateur pendant la macro
                    BlockInput(TRUE);

                    // Exécuter la macro (E ou R)
                    if (shouldTriggerE) {
                        trigger_lulu_input(L"E");
                    } else {
                        trigger_lulu_input(L"R");
                    }

                    // Dégeler les entrées
                    BlockInput(FALSE);

                    // Arrêter le thread de force du curseur
                    stop_cursor_force();

                    // Restaurer la position finale
                    restore_cursor_pos();

                    // Désactiver les protections
                    ignore_mouse_input = false;
                    macro_executing = false;
                    
                    return 1; // Bloquer la touche originale
                }
            }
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
