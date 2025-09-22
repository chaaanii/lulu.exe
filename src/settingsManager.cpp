#include "SettingsManager.h"
#include <shlobj.h>
#include <fstream>
#include <string>
#include <windows.h> // Pour MessageBoxW
#include <sys/stat.h> // Pour vérifier l'existence du fichier

std::wstring GetAppDataPath() {
    wchar_t path[MAX_PATH];
    if (SUCCEEDED(SHGetFolderPathW(NULL, CSIDL_APPDATA, NULL, 0, path))) {
        return std::wstring(path) + L"\\Lulu-Macro";
    }
    return L"";
}

bool FileExists(const std::wstring& filePath) {
    struct _stat buffer;
    return (_wstat(filePath.c_str(), &buffer) == 0);
}

void EnsureFileExists(const std::wstring& filePath) {
    if (!FileExists(filePath)) {
        // Si le fichier n'existe pas, créons-le avec des valeurs par défaut
        CreateDirectory(GetAppDataPath().c_str(), NULL); // Crée le répertoire s'il n'existe pas
        std::wofstream file(filePath);
        if (file) {
            file << L"[Buttons]\n";
            file << L"Button0=M\n";
            file << L"Button1=P\n";
            file << L"Button2=Change Position\n";
            file.close();
        }
    }
}

void SaveSettingsToINI(const std::wstring& filePath, HWND* buttons, int buttonCount) {
    EnsureFileExists(filePath); // Assurez-vous que le fichier existe
    wchar_t buffer[64];
    std::wstring section = L"Buttons";

    for (int i = 0; i < buttonCount; ++i) {
        GetWindowText(buttons[i], buffer, 64);
        std::wstring key = L"Button" + std::to_wstring(i);
        WritePrivateProfileString(section.c_str(), key.c_str(), buffer, filePath.c_str());
    }

    bool isChecked = (SendMessage(buttons[5], BM_GETCHECK, 0, 0) == BST_CHECKED);
    WritePrivateProfileString(L"Settings", L"Mouse", isChecked ? L"1" : L"2", filePath.c_str());
}

void LoadSettingsFromINI(const std::wstring& filePath, HWND* buttons, int buttonCount) {
    EnsureFileExists(filePath); // Assurez-vous que le fichier existe
    wchar_t buffer[64];
    std::wstring section = L"Buttons";

    for (int i = 0; i < buttonCount; ++i) {
        std::wstring key = L"Button" + std::to_wstring(i);
        std::wstring defaultValue = L""; // Utilisez une chaîne vide comme valeur par défaut
        DWORD result = GetPrivateProfileString(section.c_str(), key.c_str(), defaultValue.c_str(), buffer, 64, filePath.c_str());

        SetWindowText(buttons[i], buffer);
    }

    wchar_t mouseValue[8];
    GetPrivateProfileString(L"Settings", L"Mouse", L"2", mouseValue, 8, filePath.c_str());
    if (std::wstring(mouseValue) == L"1") {
        SendMessage(buttons[5], BM_SETCHECK, BST_CHECKED, 0);
    } else {
        SendMessage(buttons[5], BM_SETCHECK, BST_UNCHECKED, 0);
    }
}
