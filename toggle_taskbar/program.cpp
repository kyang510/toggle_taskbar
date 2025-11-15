#include <windows.h>

#define HOTKEY_ID 1  // Unique ID for the hotkey

void ToggleTaskbar() {
    HWND taskbarWnd = FindWindow("Shell_TrayWnd", NULL);
    HWND startBtnWnd = FindWindow("Button", NULL);

    if (!taskbarWnd)
        return;

    LONG style = GetWindowLong(taskbarWnd, GWL_STYLE);
    bool isVisible = (style & WS_VISIBLE) != 0;

    ShowWindow(taskbarWnd, isVisible ? SW_HIDE : SW_SHOW);
    ShowWindow(startBtnWnd, isVisible ? SW_HIDE : SW_SHOW);
}

// Window Procedure (message handler)
LRESULT CALLBACK HiddenWindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
    case WM_HOTKEY:
        if (wParam == HOTKEY_ID)
            ToggleTaskbar();
        break;

    case WM_DESTROY:
        UnregisterHotKey(hwnd, HOTKEY_ID);
        PostQuitMessage(0);
        break;
    }

    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

// Entry point
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE, LPSTR, int) {
    const char CLASS_NAME[] = "WinZTaskbarToggleHidden";

    WNDCLASS wc = {};
    wc.lpfnWndProc = HiddenWindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;

    RegisterClass(&wc);

    // Hidden message-only window
    HWND hwnd = CreateWindowEx(
        0, CLASS_NAME, NULL, 0, 0, 0, 0, 0,
        HWND_MESSAGE, NULL, hInstance, NULL
    );

    if (!hwnd) return 1;

    // Register Win + Z
    if (!RegisterHotKey(hwnd, HOTKEY_ID, MOD_WIN, 'Y')) {
        return 1;
    }

    // Background message loop
    MSG msg = {};
    while (GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}