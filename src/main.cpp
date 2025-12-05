#include <windows.h>
#include "MainWindow.h"
#include "resource.h"
#include "Language.h"
#include <cstdio> // For fwprintf

// 定义全局实例句柄
HINSTANCE g_hInstance = nullptr;

int WINAPI wWinMain(
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR lpCmdLine,
    _In_ int nCmdShow)
{
#if _DEBUG
    AllocConsole();
    FILE* dummy;
    freopen_s(&dummy, "CONOUT$", "w", stdout);
    freopen_s(&dummy, "CONOUT$", "w", stderr);
#endif

    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);
    UNREFERENCED_PARAMETER(nCmdShow);

    // 初始化语言管理器(自动检测系统语言)
    Lang().detectSystemLanguage();
    
    // 创建互斥量检查程序是否已经运行
    HANDLE hMutex = CreateMutexW(nullptr, TRUE, L"VRChatOSCSender_SingleInstance_Mutex");
    if (GetLastError() == ERROR_ALREADY_EXISTS) {
        // 程序已经在运行,查找已运行的窗口并激活它
        HWND existingWindow = FindWindowW(WND_CLASS_NAME, nullptr);
        if (existingWindow) {
            // 如果窗口被最小化或隐藏,恢复显示
            if (IsIconic(existingWindow)) {
                ShowWindow(existingWindow, SW_RESTORE);
            } else if (!IsWindowVisible(existingWindow)) {
                ShowWindow(existingWindow, SW_SHOW);
            }
            
            // 将窗口置于前台并激活
            SetForegroundWindow(existingWindow);
            SetActiveWindow(existingWindow);
            BringWindowToTop(existingWindow);
        }
        
        // 不显示提示框,直接退出
        if (hMutex) {
            CloseHandle(hMutex);
        }
        return 0;
    }

    g_hInstance = hInstance;

    // 创建主窗口
    MainWindow mainWindow;
    
    if (!mainWindow.create()) {
        DWORD errorCode = GetLastError();
        wchar_t errorMsg[256];
        swprintf(errorMsg, 256, Str(ErrorCreateWindow), errorCode);
        MessageBoxW(nullptr, errorMsg, Str(ErrorTitle), MB_OK | MB_ICONERROR);

        if (hMutex) {
            ReleaseMutex(hMutex);
            CloseHandle(hMutex);
        }
        return 1;
    }

    // 显示窗口
    mainWindow.show();

    // 消息循环
    MSG msg = { 0 };
    while (GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    int result = static_cast<int>(msg.wParam);

    // 释放互斥量
    if (hMutex) {
        ReleaseMutex(hMutex);
        CloseHandle(hMutex);
    }

#if _DEBUG
    FreeConsole();
#endif

    return result;
}