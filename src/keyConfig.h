#pragma once
#include <windows.h>
#include <string>
#include <map>

// Types de touches supportées
enum class KeyType {
    KEYBOARD_KEY,
    MOUSE_BUTTON
};

// Structure pour stocker une touche configurée
struct ConfiguredKey {
    KeyType type;
    int keyCode;  // Code de la touche clavier ou bouton souris
    std::wstring displayName;
    
    ConfiguredKey() : type(KeyType::KEYBOARD_KEY), keyCode(0) {}
    ConfiguredKey(KeyType t, int code, const std::wstring& name) 
        : type(t), keyCode(code), displayName(name) {}
};

// Gestionnaire des touches configurées
class KeyConfigManager {
private:
    std::map<std::wstring, ConfiguredKey> configuredKeys;
    std::wstring configFilePath;
    
public:
    KeyConfigManager();
    
    // Charger/sauvegarder la configuration
    void LoadConfig();
    void SaveConfig();
    
    // Gestion des touches
    void SetKey(const std::wstring& keyName, const ConfiguredKey& key);
    ConfiguredKey GetKey(const std::wstring& keyName);
    
    // Conversion des codes de touches
    std::wstring KeyCodeToString(int keyCode, KeyType type);
    ConfiguredKey StringToKeyCode(const std::wstring& keyName);
    
    // Vérification si une touche est configurée
    bool IsKeyConfigured(const std::wstring& keyName);
};

// Variables globales
extern KeyConfigManager g_KeyConfig;
extern ConfiguredKey g_EKey;
extern ConfiguredKey g_RKey;
