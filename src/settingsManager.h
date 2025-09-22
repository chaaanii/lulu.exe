#ifndef SETTINGS_MANAGER_H
#define SETTINGS_MANAGER_H

#include <string>
#include <windows.h>

std::wstring GetAppDataPath();
void EnsureFileExists(const std::wstring& filePath);
void SaveSettingsToINI(const std::wstring& filePath, HWND* buttons, int buttonCount);
void LoadSettingsFromINI(const std::wstring& filePath, HWND* buttons, int buttonCount);

#endif // SETTINGS_MANAGER_H
