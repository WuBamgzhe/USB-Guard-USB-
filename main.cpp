#include <windows.h>
#include <gdiplus.h>
#include <dbt.h>
#include <string>
#include <vector>

#pragma comment (lib,"Gdiplus.lib")
#pragma comment (lib,"User32.lib")
#pragma comment (lib,"Advapi32.lib")
#pragma comment (lib,"Gdi32.lib")

using namespace Gdiplus;

typedef BOOL(WINAPI* pBlockCreate)(HWND, LPCWSTR);
typedef BOOL(WINAPI* pBlockDestroy)(HWND);
pBlockCreate _CreateReason = NULL;
pBlockDestroy _DestroyReason = NULL;

HINSTANCE g_hInst;
HWND g_hUI = NULL;
HWND g_hHidden = NULL;
ULONG_PTR g_token;

// 快速设备检测
bool HasRemovableDrive() {
    wchar_t drives[256];
    if (GetLogicalDriveStringsW(255, drives)) {
        wchar_t* p = drives;
        while (*p) {
            if (GetDriveTypeW(p) == DRIVE_REMOVABLE) return true;
            p += wcslen(p) + 1;
        }
    }
    return false;
}

// 界面绘制：修复了之前可能存在的刷新问题
LRESULT CALLBACK UIProc(HWND hwnd, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_PAINT) {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);
        Graphics g(hdc);
        g.SetSmoothingMode(SmoothingModeAntiAlias);
        g.Clear(Color(255, 30, 30, 30));

        FontFamily ff(L"Microsoft YaHei");
        Font fT(&ff, 24, FontStyleBold, UnitPixel);
        Font fB(&ff, 15, FontStyleRegular, UnitPixel);
        SolidBrush wB(Color(255, 230, 230, 230));
        SolidBrush rB(Color(255, 255, 60, 60));

        if (GetWindowLongPtr(hwnd, GWLP_USERDATA) == 1) {
            g.DrawString(L"USB Guard x64 - \x5b89\x88c5\x6210\x529f", -1, &fT, PointF(30, 30), &rB);
            g.DrawString(L"\x5df2\x5f00\x542f\x9ad8\x4f18\x5148\x7ea7\x62e6\x622a\x6a21\x5f0f\x30\x32\x30\n\x68c0\x6d4b\x5230\x5916\x7f6e\x8bbe\x5907\x65f6\xff0c\x5173\x673a\x5c06\x88ab\x5f3a\x5236\x6302\x8d77\x30\x32\x30", -1, &fB, PointF(30, 90), &wB);
        } else {
            g.DrawString(L"\x7cfb\x7edf\x5df2\x9501\x5b9a\xff1a\x8bf7\x79fb\x9664\x20\x55\x20\x76d8", -1, &fT, PointF(30, 40), &rB);
            g.DrawString(L"\x4e3a\x4e86\x4fdd\x62a4\x6570\x636e\x5b89\x5168\xff0c\x8bf7\x62d4\x51fa\x5916\x7f6e\x5b58\x50a8\x8bbe\x5907\x540e\x518d\x5173\x673a\x30\x32\x30", -1, &fB, PointF(30, 100), &wB);
        }
        EndPaint(hwnd, &ps);
    } else if (m == WM_COMMAND && LOWORD(w) == 102) {
        DestroyWindow(hwnd);
    }
    return DefWindowProc(hwnd, m, w, l);
}

// 核心监控窗逻辑
LRESULT CALLBACK HideProc(HWND hwnd, UINT m, WPARAM w, LPARAM l) {
    if (m == WM_QUERYENDSESSION) {
        if (HasRemovableDrive()) {
            if (_CreateReason) _CreateReason(hwnd, L"USB Guard: Data Protection Active");
            if (!g_hUI) {
                int sw = GetSystemMetrics(SM_CXSCREEN), sh = GetSystemMetrics(SM_CYSCREEN);
                g_hUI = CreateWindowExW(WS_EX_TOPMOST, L"USB_UI", L"USB Guard", WS_POPUP | WS_VISIBLE, (sw - 550) / 2, (sh - 350) / 2, 550, 350, NULL, NULL, g_hInst, NULL);
                CreateWindowW(L"BUTTON", L"\x786e\x8ba4", WS_CHILD | WS_VISIBLE, 200, 260, 150, 45, g_hUI, (HMENU)102, g_hInst, NULL);
                SetForegroundWindow(g_hUI);
            }
            return FALSE; // 拦截核心：必须返回 FALSE
        }
        return TRUE;
    } else if (m == WM_DEVICECHANGE) {
        if (!HasRemovableDrive()) {
            if (_DestroyReason) _DestroyReason(hwnd);
            if (g_hUI) DestroyWindow(g_hUI);
        } else {
            if (_CreateReason) _CreateReason(hwnd, L"USB Guard Active");
        }
    }
    return DefWindowProc(hwnd, m, w, l);
}

int WINAPI WinMain(HINSTANCE hi, HINSTANCE hpi, LPSTR lp, int n) {
    g_hInst = hi;
    GdiplusStartupInput si;
    GdiplusStartup(&g_token, &si, NULL);

    // 提高进程关机优先级 (0x3FF 为最高级别之一)
    SetProcessShutdownParameters(0x3FF, 0);

    WNDCLASSW wc = { 0 };
    wc.lpfnWndProc = UIProc; wc.hInstance = hi; wc.hCursor = LoadCursor(NULL, IDC_ARROW); wc.lpszClassName = L"USB_UI";
    RegisterClassW(&wc);
    WNDCLASSW wcH = { 0 };
    wcH.lpfnWndProc = HideProc; wcH.hInstance = hi; wcH.lpszClassName = L"USB_HIDE";
    RegisterClassW(&wcH);

    HMODULE hU = GetModuleHandleW(L"user32.dll");
    _CreateReason = (pBlockCreate)GetProcAddress(hU, "ShutdownBlockReasonCreate");
    _DestroyReason = (pBlockDestroy)GetProcAddress(hU, "ShutdownBlockReasonDestroy");

    if (strstr(lp, "/setup")) {
        int sw = GetSystemMetrics(SM_CXSCREEN), sh = GetSystemMetrics(SM_CYSCREEN);
        HWND hS = CreateWindowExW(WS_EX_TOPMOST, L"USB_UI", L"Setup", WS_POPUP | WS_VISIBLE, (sw - 550) / 2, (sh - 350) / 2, 550, 350, NULL, NULL, hi, NULL);
        SetWindowLongPtr(hS, GWLP_USERDATA, 1);
        CreateWindowW(L"BUTTON", L"\x5b8c\x6210", WS_CHILD | WS_VISIBLE, 200, 260, 150, 45, hS, (HMENU)102, hi, NULL);
        MSG m; while (GetMessage(&m, NULL, 0, 0)) { TranslateMessage(&m); DispatchMessage(&m); if (!IsWindow(hS)) break; }
    }

    CreateMutexW(NULL, TRUE, L"Global\\USBGuard_x64_Turbo");
    if (GetLastError() == ERROR_ALREADY_EXISTS) return 0;

    g_hHidden = CreateWindowW(L"USB_HIDE", L"", 0, 0, 0, 0, 0, NULL, NULL, hi, NULL);
    if (HasRemovableDrive() && _CreateReason) _CreateReason(g_hHidden, L"USB Guard Active");

    MSG msg; while (GetMessage(&msg, NULL, 0, 0)) { TranslateMessage(&msg); DispatchMessage(&msg); }
    GdiplusShutdown(g_token);
    return 0;
}