// Reads a hotkey written like "Ctrl+Alt+Space" into RegisterHotKey's modifiers and virtual key,
// and registers/unregisters it for a window's WM_HOTKEY messages.
// Slate header: extracted from NanoCast for Windows, licensed under the GNU AGPL-3.0 (see LICENSE).
#pragma once
#include <windows.h>
#include <cwctype>
#include <optional>
#include <string>
#pragma comment(lib, "user32")

namespace hotkey {

struct Hotkey {
    UINT mods = 0, vk = 0;
};

// Modifiers: Ctrl, Alt, Shift, Win. Key: a letter, digit, F1-F24, a named key, or one character. Case-blind.
inline std::optional<Hotkey> parse(const std::wstring& text) {
    static const struct { const wchar_t* name; UINT value; bool mod; } names[] = {
        {L"ctrl", MOD_CONTROL, true},  {L"control", MOD_CONTROL, true}, {L"alt", MOD_ALT, true},
        {L"shift", MOD_SHIFT, true},   {L"win", MOD_WIN, true},         {L"space", VK_SPACE, false},
        {L"tab", VK_TAB, false},       {L"enter", VK_RETURN, false},    {L"esc", VK_ESCAPE, false},
        {L"backspace", VK_BACK, false}, {L"insert", VK_INSERT, false},  {L"delete", VK_DELETE, false},
        {L"home", VK_HOME, false},     {L"end", VK_END, false},         {L"pageup", VK_PRIOR, false},
        {L"pagedown", VK_NEXT, false}, {L"up", VK_UP, false},           {L"down", VK_DOWN, false},
        {L"left", VK_LEFT, false},     {L"right", VK_RIGHT, false},
    };
    Hotkey key;
    size_t start = 0;
    while (start <= text.size()) {
        size_t plus = text.find(L'+', start + 1);  // from start + 1, so a lone "+" can be the key
        if (plus == std::wstring::npos) plus = text.size();
        std::wstring part = text.substr(start, plus - start);
        start = plus + 1;
        size_t a = part.find_first_not_of(L" \t"), b = part.find_last_not_of(L" \t");
        if (a == std::wstring::npos) return std::nullopt;
        part = part.substr(a, b - a + 1);
        for (auto& c : part) c = (wchar_t)towlower(c);

        UINT vk = 0;
        bool found = false;
        for (auto& n : names) {
            if (part != n.name) continue;
            found = true;
            if (n.mod) key.mods |= n.value;
            else vk = n.value;
        }
        if (!found && part.size() == 1 && ((part[0] >= 'a' && part[0] <= 'z') || (part[0] >= '0' && part[0] <= '9')))
            vk = towupper(part[0]);
        else if (!found && part.size() >= 2 && part.size() <= 3 && part[0] == 'f') {
            int n = _wtoi(part.c_str() + 1);
            if (n >= 1 && n <= 24 && std::to_wstring(n) == part.substr(1)) vk = VK_F1 + n - 1;
        } else if (!found && part.size() == 1) {
            SHORT scan = VkKeyScanW(part[0]);  // punctuation, as the current keyboard layout places it
            if (scan != -1 && !(scan & 0x0600)) vk = LOBYTE(scan);  // only if it needs no Ctrl or Alt
        }
        if (!found && !vk) return std::nullopt;
        if (vk) {
            if (key.vk) return std::nullopt;  // two keys
            key.vk = vk;
        }
    }
    if (!key.vk) return std::nullopt;
    return key;
}

// Registers a parsed hotkey on hwnd; WM_HOTKEY arrives with wParam = id. Auto-repeat is off by default.
inline bool bind(HWND hwnd, int id, const Hotkey& key, bool noRepeat = true) {
    return RegisterHotKey(hwnd, id, key.mods | (noRepeat ? MOD_NOREPEAT : 0u), key.vk) != FALSE;
}

inline void unbind(HWND hwnd, int id) { UnregisterHotKey(hwnd, id); }

}  // namespace hotkey
