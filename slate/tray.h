// Tray icon, balloon and popup-menu helpers around Shell_NotifyIconW. The owner window receives the
// callback message (lParam = mouse message, e.g. WM_LBUTTONUP / WM_RBUTTONUP) and re-adds on
// taskbarCreated() because Explorer drops icons when it restarts.
// Slate header: extracted from NanoCast for Windows, licensed under the GNU AGPL-3.0 (see LICENSE).
#pragma once
#include <windows.h>
#include <shellapi.h>
#include <string>
#include <vector>
#pragma comment(lib, "user32")
#pragma comment(lib, "shell32")

namespace tray {

// lParam of the callback message sent to the owner window when the icon is clicked.
inline constexpr UINT kCallback = WM_APP + 1;

namespace detail {
inline bool send(DWORD action, HWND hwnd, UINT id, HICON icon, const std::wstring& tip, UINT flags, UINT callback) {
    NOTIFYICONDATAW nid{sizeof nid};
    nid.hWnd = hwnd;
    nid.uID = id;
    nid.uFlags = flags;
    nid.uCallbackMessage = callback;
    nid.hIcon = icon;
    if (!tip.empty()) wcsncpy_s(nid.szTip, tip.c_str(), _TRUNCATE);
    return Shell_NotifyIconW(action, &nid) != FALSE;
}
}  // namespace detail

// Adds or updates the icon. Callback messages arrive as `callback` (kCallback unless overridden).
inline bool add(HWND hwnd, UINT id, HICON icon, const std::wstring& tip, UINT callback = kCallback) {
    return detail::send(NIM_ADD, hwnd, id, icon, tip, NIF_ICON | NIF_MESSAGE | NIF_TIP, callback);
}
inline bool modify(HWND hwnd, UINT id, HICON icon, const std::wstring& tip, UINT callback = kCallback) {
    return detail::send(NIM_MODIFY, hwnd, id, icon, tip, NIF_ICON | NIF_MESSAGE | NIF_TIP, callback);
}
inline bool remove(HWND hwnd, UINT id) {
    NOTIFYICONDATAW nid{sizeof nid};
    nid.hWnd = hwnd;
    nid.uID = id;
    return Shell_NotifyIconW(NIM_DELETE, &nid) != FALSE;
}

// Shows an info balloon; the icon must already exist.
inline bool balloon(HWND hwnd, UINT id, const std::wstring& title, const std::wstring& text) {
    NOTIFYICONDATAW nid{sizeof nid};
    nid.hWnd = hwnd;
    nid.uID = id;
    nid.uFlags = NIF_INFO;
    nid.dwInfoFlags = NIIF_INFO;
    wcsncpy_s(nid.szInfoTitle, title.c_str(), _TRUNCATE);
    wcsncpy_s(nid.szInfo, text.c_str(), _TRUNCATE);
    return Shell_NotifyIconW(NIM_MODIFY, &nid) != FALSE;
}

// Message id broadcast by Explorer when the taskbar is recreated; register it once and compare in the wndProc.
inline UINT taskbarCreated() {
    static const UINT message = RegisterWindowMessageW(L"TaskbarCreated");
    return message;
}

struct MenuItem {
    UINT id = 0;
    const wchar_t* label = nullptr;  // nullptr draws a separator
    bool checked = false;
    bool enabled = true;
};

// Builds the popup menu without showing it; the caller owns the returned HMENU (DestroyMenu).
inline HMENU buildMenu(const std::vector<MenuItem>& items) {
    HMENU menu = CreatePopupMenu();
    if (!menu) return nullptr;
    for (const MenuItem& item : items) {
        if (!item.label) {
            AppendMenuW(menu, MF_SEPARATOR, 0, nullptr);
            continue;
        }
        UINT flags = MF_STRING | (item.enabled ? 0u : MF_GRAYED) | (item.checked ? MF_CHECKED : 0u);
        AppendMenuW(menu, flags, item.id, item.label);
    }
    return menu;
}

// Shows a popup menu at screen `at`; returns the chosen item id or 0. Takes the foreground so it dismisses
// on click-away.
inline UINT showMenu(HWND owner, POINT at, const std::vector<MenuItem>& items) {
    HMENU menu = buildMenu(items);
    if (!menu) return 0;
    SetForegroundWindow(owner);
    UINT cmd = (UINT)TrackPopupMenu(menu, TPM_RIGHTBUTTON | TPM_RETURNCMD | TPM_NONOTIFY, at.x, at.y, 0, owner,
                                    nullptr);
    PostMessageW(owner, WM_NULL, 0, 0);
    DestroyMenu(menu);
    return cmd;
}

}  // namespace tray
