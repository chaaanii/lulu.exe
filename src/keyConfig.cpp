r#include "keyConfig.h"
#include "SettingsManager.h"
#include <sstream>

KeyConfigManager g_KeyConfig;
ConfiguredKey g_EKey;
ConfiguredKey g_RKey;

KeyConfigManager::KeyConfigManager() {
    configFilePath = GetAppDataPath() + L"\\keyconfig.ini";
    LoadConfig();
}

void KeyConfigManager::LoadConfig() {
    wchar_t buffer[256];
    
    // Charger la touche E
    GetPrivateProfileString(L"Keys", L"E_Key", L"", buffer, 256, configFilePath.c_str());
    if (wcslen(buffer) > 0) {
        g_EKey = StringToKeyCode(buffer);
    } else {
        // Valeur par défaut : XButton1
        g_EKey = ConfiguredKey(KeyType::MOUSE_BUTTON, 131072, L"Mouse Button 4");
    }
    
    // Charger la touche R
    GetPrivateProfileString(L"Keys", L"R_Key", L"", buffer, 256, configFilePath.c_str());
    if (wcslen(buffer) > 0) {
        g_RKey = StringToKeyCode(buffer);
    } else {
        // Valeur par défaut : XButton2
        g_RKey = ConfiguredKey(KeyType::MOUSE_BUTTON, 65536, L"Mouse Button 5");
    }
}

void KeyConfigManager::SaveConfig() {
    // Sauvegarder la touche E
    std::wstring eKeyStr = KeyCodeToString(g_EKey.keyCode, g_EKey.type);
    WritePrivateProfileString(L"Keys", L"E_Key", eKeyStr.c_str(), configFilePath.c_str());
    
    // Sauvegarder la touche R
    std::wstring rKeyStr = KeyCodeToString(g_RKey.keyCode, g_RKey.type);
    WritePrivateProfileString(L"Keys", L"R_Key", rKeyStr.c_str(), configFilePath.c_str());
}

void KeyConfigManager::SetKey(const std::wstring& keyName, const ConfiguredKey& key) {
    configuredKeys[keyName] = key;
    
    if (keyName == L"E") {
        g_EKey = key;
    } else if (keyName == L"R") {
        g_RKey = key;
    }
}

ConfiguredKey KeyConfigManager::GetKey(const std::wstring& keyName) {
    if (keyName == L"E") {
        return g_EKey;
    } else if (keyName == L"R") {
        return g_RKey;
    }
    
    auto it = configuredKeys.find(keyName);
    if (it != configuredKeys.end()) {
        return it->second;
    }
    
    return ConfiguredKey();
}

std::wstring KeyConfigManager::KeyCodeToString(int keyCode, KeyType type) {
    if (type == KeyType::MOUSE_BUTTON) {
        switch (keyCode) {
            case 131072: return L"XButton1";
            case 65536: return L"XButton2";
            case 1: return L"Left Click";
            case 2: return L"Right Click";
            case 4: return L"Middle Click";
            default: return L"Unknown Mouse";
        }
    } else {
        // Pour les touches clavier, utiliser l'API Windows
        wchar_t keyName[32];
        if (GetKeyNameText(MapVirtualKey(keyCode, MAPVK_VK_TO_VSC) << 16, keyName, 32) > 0) {
            return std::wstring(keyName);
        }
        return L"Unknown Key";
    }
}

ConfiguredKey KeyConfigManager::StringToKeyCode(const std::wstring& keyName) {
    // Boutons souris
    if (keyName == L"XButton1") {
        return ConfiguredKey(KeyType::MOUSE_BUTTON, 131072, L"Mouse Button 4");
    } else if (keyName == L"XButton2") {
        return ConfiguredKey(KeyType::MOUSE_BUTTON, 65536, L"Mouse Button 5");
    } else if (keyName == L"Left Click") {
        return ConfiguredKey(KeyType::MOUSE_BUTTON, 1, L"Left Click");
    } else if (keyName == L"Right Click") {
        return ConfiguredKey(KeyType::MOUSE_BUTTON, 2, L"Right Click");
    } else if (keyName == L"Middle Click") {
        return ConfiguredKey(KeyType::MOUSE_BUTTON, 4, L"Middle Click");
    }
    
    // Touches clavier (conversion basique)
    if (keyName == L"E") {
        return ConfiguredKey(KeyType::KEYBOARD_KEY, 0x45, L"E");
    } else if (keyName == L"R") {
        return ConfiguredKey(KeyType::KEYBOARD_KEY, 0x52, L"R");
    } else if (keyName == L"Q") {
        return ConfiguredKey(KeyType::KEYBOARD_KEY, 0x51, L"Q");
    } else if (keyName == L"W") {
        return ConfiguredKey(KeyType::KEYBOARD_KEY, 0x57, L"W");
    } else if (keyName == L"T") {
        return ConfiguredKey(KeyType::KEYBOARD_KEY, 0x54, L"T");
    } else if (keyName == L"D") {
        return ConfiguredKey(KeyType::KEYBOARD_KEY, 0x44, L"D");
    } else if (keyName == L"F") {
        return ConfiguredKey(KeyType::KEYBOARD_KEY, 0x46, L"F");
    } else if (keyName == L"G") {
        return ConfiguredKey(KeyType::KEYBOARD_KEY, 0x47, L"G");
    } else if (keyName == L"Z") {
        return ConfiguredKey(KeyType::KEYBOARD_KEY, 0x5A, L"Z");
    } else if (keyName == L"X") {
        return ConfiguredKey(KeyType::KEYBOARD_KEY, 0x58, L"X");
    } else if (keyName == L"C") {
        return ConfiguredKey(KeyType::KEYBOARD_KEY, 0x43, L"C");
    } else if (keyName == L"V") {
        return ConfiguredKey(KeyType::KEYBOARD_KEY, 0x56, L"V");
    } else if (keyName == L"B") {
        return ConfiguredKey(KeyType::KEYBOARD_KEY, 0x42, L"B");
    } else if (keyName == L"SPACE") {
        return ConfiguredKey(KeyType::KEYBOARD_KEY, VK_SPACE, L"Space");
    } else if (keyName == L"SHIFT") {
        return ConfiguredKey(KeyType::KEYBOARD_KEY, VK_SHIFT, L"Shift");
    } else if (keyName == L"CTRL") {
        return ConfiguredKey(KeyType::KEYBOARD_KEY, VK_CONTROL, L"Ctrl");
    } else if (keyName == L"ALT") {
        return ConfiguredKey(KeyType::KEYBOARD_KEY, VK_MENU, L"Alt");
    }
    
    // Par défaut, retourner une touche invalide
    return ConfiguredKey();
}

bool KeyConfigManager::IsKeyConfigured(const std::wstring& keyName) {
    if (keyName == L"E" || keyName == L"R") {
        return true; // Toujours configurées
    }
    
    return configuredKeys.find(keyName) != configuredKeys.end();
}
