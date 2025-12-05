#include "MainWindow.h"
#include "resource.h"
#include "Language.h"
#include <commctrl.h>
#include <shellapi.h>
#include <sstream>
#include <algorithm>

#pragma comment(lib, "comctl32.lib")

// 字符串转换辅助函数
static std::wstring StringToWString(const std::string& str) {
    if (str.empty()) return std::wstring();
    int size = MultiByteToWideChar(CP_UTF8, 0, str.c_str(), -1, nullptr, 0);
    std::wstring result(size - 1, 0);
    MultiByteToWideChar(CP_UTF8, 0, str.c_str(), -1, &result[0], size);
    return result;
}

static std::string WStringToString(const std::wstring& wstr) {
    if (wstr.empty()) return std::string();
    int size = WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1, nullptr, 0, nullptr, nullptr);
    std::string result(size - 1, 0);
    WideCharToMultiByte(CP_UTF8, 0, wstr.c_str(), -1, &result[0], size, nullptr, nullptr);
    return result;
}

MainWindow::MainWindow()
    : m_hwnd(nullptr)
    , m_oldEditProc(nullptr)
    , m_hEditMessage(nullptr)
    , m_hBtnSend(nullptr)
    , m_hBtnClear(nullptr)
    , m_hCheckFix(nullptr)
    , m_hBtnHistory(nullptr)
    , m_hStatusBar(nullptr)
    , m_hGroupBox(nullptr)
    , m_isFixed(false)
    , m_isMinimized(false)
    , m_trayIconCreated(false)
{
    ZeroMemory(&m_nid, sizeof(m_nid));
}

MainWindow::~MainWindow() {
    removeTrayIcon();
}

bool MainWindow::create() {
    // 注册窗口类
    WNDCLASSEXW wc = { 0 };
    wc.cbSize = sizeof(WNDCLASSEXW);
    wc.style = CS_HREDRAW | CS_VREDRAW;
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = g_hInstance;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.lpszClassName = WND_CLASS_NAME;
    
    // 尝试加载自定义图标，如果失败则使用系统默认图标
    wc.hIcon = LoadIcon(g_hInstance, MAKEINTRESOURCE(IDI_TRAY_ICON));
    if (!wc.hIcon) {
        wc.hIcon = LoadIcon(nullptr, IDI_APPLICATION);
    }
    
    wc.hIconSm = LoadIcon(g_hInstance, MAKEINTRESOURCE(IDI_TRAY_ICON));
    if (!wc.hIconSm) {
        wc.hIconSm = LoadIcon(nullptr, IDI_APPLICATION);
    }

    if (!RegisterClassExW(&wc)) {
        return false;
    }

    // 创建主窗口
    m_hwnd = CreateWindowExW(
        0,
        WND_CLASS_NAME,
        Str(WindowTitle),
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT,
        450, 250,
        nullptr, nullptr,
        g_hInstance,
        this
    );

    if (!m_hwnd) {
        return false;
    }

    // 初始化OSC客户端
    m_oscClient.initialize();

    // 创建控件
    createControls();

    // 设置窗口居中偏下
    centerWindow();

    // 创建系统托盘图标
    createTrayIcon();

    // 注册全局快捷键 Alt+X
    RegisterHotKey(m_hwnd, HOTKEY_TOGGLE_WINDOW, MOD_ALT | MOD_NOREPEAT, 'X');

    return true;
}

void MainWindow::createControls() {
    // 初始化Common Controls
    INITCOMMONCONTROLSEX icex;
    icex.dwSize = sizeof(INITCOMMONCONTROLSEX);
    icex.dwICC = ICC_STANDARD_CLASSES;
    InitCommonControlsEx(&icex);

    // 创建统一字体 - 使用系统默认UI字体风格
    HFONT hFont = CreateFontW(
        -13,                         // 字体高度
        0,                           // 字体宽度 (自动)
        0,                           // 倾斜角度
        0,                           // 基线角度
        FW_NORMAL,                   // 字体粗细 (标准粗细)
        FALSE,                       // 斜体
        FALSE,                       // 下划线
        FALSE,                       // 删除线
        DEFAULT_CHARSET,             // 字符集
        OUT_DEFAULT_PRECIS,          // 输出精度
        CLIP_DEFAULT_PRECIS,         // 裁剪精度
        CLEARTYPE_QUALITY,           // 字体质量 (ClearType抗锯齿)
        DEFAULT_PITCH | FF_DONTCARE, // 字体间距和系列
        L"Segoe UI"                  // 字体名称 (Windows系统UI字体)
    );

    // 创建分组框
    m_hGroupBox = CreateWindowW(
        L"BUTTON", Str(GroupBoxTitle),
        WS_CHILD | WS_VISIBLE | BS_GROUPBOX,
        10, 10, 410, 110,
        m_hwnd, nullptr, g_hInstance, nullptr
    );
    SendMessageW(m_hGroupBox, WM_SETFONT, (WPARAM)hFont, TRUE);

    // 创建多行编辑框
    m_hEditMessage = CreateWindowExW(
        WS_EX_CLIENTEDGE,
        L"EDIT", L"",
        WS_CHILD | WS_VISIBLE | WS_VSCROLL | ES_MULTILINE | ES_AUTOVSCROLL | ES_WANTRETURN,
        20, 30, 390, 80,
        m_hwnd, (HMENU)IDC_EDIT_MESSAGE, g_hInstance, nullptr
    );
    
    // 子类化编辑框以处理键盘消息
    m_oldEditProc = (WNDPROC)SetWindowLongPtr(m_hEditMessage, GWLP_WNDPROC, (LONG_PTR)EditSubclassProc);
    SetWindowLongPtr(m_hEditMessage, GWLP_USERDATA, (LONG_PTR)this);
    SendMessageW(m_hEditMessage, WM_SETFONT, (WPARAM)hFont, TRUE);

    // 创建按钮行
    m_hBtnSend = CreateWindowW(
        L"BUTTON", Str(BtnSend),
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        10, 130, 140, 30,
        m_hwnd, (HMENU)IDC_BTN_SEND, g_hInstance, nullptr
    );
    SendMessageW(m_hBtnSend, WM_SETFONT, (WPARAM)hFont, TRUE);

    m_hBtnClear = CreateWindowW(
        L"BUTTON", Str(BtnClear),
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        160, 130, 60, 30,
        m_hwnd, (HMENU)IDC_BTN_CLEAR, g_hInstance, nullptr
    );
    SendMessageW(m_hBtnClear, WM_SETFONT, (WPARAM)hFont, TRUE);

    m_hCheckFix = CreateWindowW(
        L"BUTTON", Str(CheckFix),
        WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX,
        230, 130, 80, 30,
        m_hwnd, (HMENU)IDC_CHECK_FIX, g_hInstance, nullptr
    );
    SendMessageW(m_hCheckFix, WM_SETFONT, (WPARAM)hFont, TRUE);

    m_hBtnHistory = CreateWindowW(
        L"BUTTON", Str(BtnHistory),
        WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
        320, 130, 80, 30,
        m_hwnd, (HMENU)IDC_BTN_HISTORY, g_hInstance, nullptr
    );
    SendMessageW(m_hBtnHistory, WM_SETFONT, (WPARAM)hFont, TRUE);

    // 创建状态栏
    m_hStatusBar = CreateWindowW(
        STATUSCLASSNAMEW, Str(StatusReady),
        WS_CHILD | WS_VISIBLE | SBARS_SIZEGRIP,
        0, 0, 0, 0,
        m_hwnd, (HMENU)IDC_STATUS_BAR, g_hInstance, nullptr
    );
    SendMessageW(m_hStatusBar, WM_SETFONT, (WPARAM)hFont, TRUE);
}

void MainWindow::centerWindow() {
    RECT rc;
    GetWindowRect(m_hwnd, &rc);
    int width = rc.right - rc.left;
    int height = rc.bottom - rc.top;

    int screenWidth = GetSystemMetrics(SM_CXSCREEN);
    int screenHeight = GetSystemMetrics(SM_CYSCREEN);

    int x = (screenWidth - width) / 2;
    int y = (screenHeight - height) * 2 / 3;

    SetWindowPos(m_hwnd, nullptr, x, y, width, height, SWP_NOZORDER);
}

void MainWindow::resizeControls() {
    RECT clientRect;
    GetClientRect(m_hwnd, &clientRect);
    
    int clientWidth = clientRect.right - clientRect.left;
    int clientHeight = clientRect.bottom - clientRect.top;
    
    // 获取状态栏高度
    RECT statusRect;
    GetWindowRect(m_hStatusBar, &statusRect);
    int statusHeight = statusRect.bottom - statusRect.top;
    
    // 定义边距和间距
    const int margin = 10;
    const int spacing = 10;
    const int btnHeight = 30;
    const int groupBoxTitleHeight = 20;
    
    // 计算可用高度(减去状态栏和底部按钮区域)
    int availableHeight = clientHeight - statusHeight - btnHeight - margin * 3;
    
    // 计算分组框高度
    int groupBoxHeight = availableHeight;
    int groupBoxWidth = clientWidth - margin * 2;
    
    // 调整分组框
    SetWindowPos(m_hGroupBox, nullptr,
                 margin, margin,
                 groupBoxWidth, groupBoxHeight,
                 SWP_NOZORDER);
    
    // 调整编辑框(在分组框内部,留出标题空间)
    int editX = margin * 2;
    int editY = margin + groupBoxTitleHeight;
    int editWidth = groupBoxWidth - margin * 2;
    int editHeight = groupBoxHeight - groupBoxTitleHeight - margin;
    
    SetWindowPos(m_hEditMessage, nullptr,
                 editX, editY,
                 editWidth, editHeight,
                 SWP_NOZORDER);
    
    // 按钮行的Y坐标(在分组框下方)
    int btnY = margin + groupBoxHeight + margin;
    
    // 调整按钮位置(保持相对位置,但右侧按钮靠右对齐)
    int btnSendWidth = 140;
    int btnClearWidth = 60;
    int btnCheckWidth = 80;
    int btnHistoryWidth = 80;
    
    // "发送消息"按钮
    SetWindowPos(m_hBtnSend, nullptr,
                 margin, btnY,
                 btnSendWidth, btnHeight,
                 SWP_NOZORDER);
    
    // "清空"按钮
    SetWindowPos(m_hBtnClear, nullptr,
                 margin + btnSendWidth + spacing, btnY,
                 btnClearWidth, btnHeight,
                 SWP_NOZORDER);
    
    // "历史记录"按钮(右对齐)
    SetWindowPos(m_hBtnHistory, nullptr,
                 clientWidth - margin - btnHistoryWidth, btnY,
                 btnHistoryWidth, btnHeight,
                 SWP_NOZORDER);
    
    // "固定消息"复选框(在历史记录按钮左侧)
    SetWindowPos(m_hCheckFix, nullptr,
                 clientWidth - margin - btnHistoryWidth - spacing - btnCheckWidth, btnY,
                 btnCheckWidth, btnHeight,
                 SWP_NOZORDER);
    
    // 状态栏自动调整
    SendMessageW(m_hStatusBar, WM_SIZE, 0, 0);
    
    // 强制重绘
    InvalidateRect(m_hwnd, nullptr, TRUE);
}

void MainWindow::show() {
    ShowWindow(m_hwnd, SW_SHOW);
    UpdateWindow(m_hwnd);
    SetForegroundWindow(m_hwnd);
    SetFocus(m_hEditMessage);
    m_isMinimized = false;
}

void MainWindow::hide() {
    ShowWindow(m_hwnd, SW_HIDE);
    m_isMinimized = true;
}

void MainWindow::toggleVisibility() {
    if (m_isMinimized || !IsWindowVisible(m_hwnd)) {
        show();
    } else {
        hide();
    }
}

std::string MainWindow::getMessageText() {
    int length = GetWindowTextLengthW(m_hEditMessage);
    if (length == 0) return std::string();

    std::wstring wtext(length + 1, 0);
    GetWindowTextW(m_hEditMessage, &wtext[0], length + 1);
    wtext.resize(length);

    return WStringToString(wtext);
}

void MainWindow::setMessageText(const std::string& text) {
    std::wstring wtext = StringToWString(text);
    SetWindowTextW(m_hEditMessage, wtext.c_str());
}

void MainWindow::updateStatus(const std::wstring& text) {
    SendMessageW(m_hStatusBar, SB_SETTEXTW, 0, (LPARAM)text.c_str());
}

void MainWindow::sendMessage() {
    std::string message = getMessageText();
    
    // 移除末尾的换行符，但保留其他空格
    while (!message.empty() && (message.back() == '\n' || message.back() == '\r')) {
        message.pop_back();
    }

    if (message.empty()) {
        updateStatus(Str(StatusInputMessage));
        return;
    }

    // 限制消息长度
    if (message.length() > 144) {
        message = message.substr(0, 144);
        updateStatus(Str(StatusTruncated));
    }

    // 发送OSC消息
    if (m_oscClient.sendChatMessage(message, true)) {
        m_historyManager.addRecord(message);
        SetWindowTextW(m_hEditMessage, L"");
        updateStatus(std::wstring(Str(StatusSent)) + StringToWString(message));
    } else {
        updateStatus(Str(StatusSendFailed));
    }
}

void MainWindow::clearMessage() {
    SetWindowTextW(m_hEditMessage, L"");
    updateStatus(Str(StatusCleared));
}

void MainWindow::toggleFixedMessage() {
    bool checked = (SendMessageW(m_hCheckFix, BM_GETCHECK, 0, 0) == BST_CHECKED);

    if (checked) {
        std::string message = getMessageText();
        
        while (!message.empty() && (message.back() == '\n' || message.back() == '\r')) {
            message.pop_back();
        }

        if (message.empty()) {
            updateStatus(Str(StatusInputFixFirst));
            SendMessageW(m_hCheckFix, BM_SETCHECK, BST_UNCHECKED, 0);
            return;
        }

        if (message.length() > 144) {
            message = message.substr(0, 144);
        }

        m_fixedMessage = message;
        m_isFixed = true;

        // 立即发送第一次
        m_oscClient.sendChatMessage(m_fixedMessage, true);
        
        // 设置定时器，每50秒发送一次
        SetTimer(m_hwnd, IDT_FIXED_MESSAGE, 50000, nullptr);
        
        updateStatus(std::wstring(Str(StatusFixedMessage)) + StringToWString(m_fixedMessage));
    } else {
        m_isFixed = false;
        KillTimer(m_hwnd, IDT_FIXED_MESSAGE);
        
        // 发送空格消息覆盖清除聊天框中的固定消息
        m_oscClient.sendChatMessage(" ", true);
        
        updateStatus(Str(StatusCancelFixed));
    }
}

void MainWindow::onFixedMessageTimer() {
    if (m_isFixed && !m_fixedMessage.empty()) {
        m_oscClient.sendChatMessage(m_fixedMessage, true);
    }
}

void MainWindow::showHistoryWindow() {
    const auto& records = m_historyManager.getRecords();
    
    if (records.empty()) {
        MessageBoxW(m_hwnd, Str(HistoryNoRecords), Str(HistoryTitle), MB_OK | MB_ICONINFORMATION);
        return;
    }
    
    // 创建历史记录对话框
    DialogBoxParamW(g_hInstance, MAKEINTRESOURCEW(IDD_HISTORY_DIALOG),
                    m_hwnd, HistoryDialogProc, (LPARAM)this);
}

// 历史记录对话框过程
INT_PTR CALLBACK MainWindow::HistoryDialogProc(HWND hwndDlg, UINT message, WPARAM wParam, LPARAM lParam) {
    static MainWindow* pThis = nullptr;
    
    switch (message) {
        case WM_INITDIALOG: {
            pThis = reinterpret_cast<MainWindow*>(lParam);
            
            // 设置对话框标题
            SetWindowTextW(hwndDlg, Str(HistoryTitle));
            
            // 设置按钮文本
            SetDlgItemTextW(hwndDlg, IDC_BTN_USE, Str(HistoryBtnUse));
            SetDlgItemTextW(hwndDlg, IDC_BTN_COPY, Str(HistoryBtnCopy));
            SetDlgItemTextW(hwndDlg, IDC_BTN_CLEAR_HISTORY, Str(HistoryBtnClear));
            SetDlgItemTextW(hwndDlg, IDCANCEL, Str(HistoryBtnClose));
            
            // 获取列表框句柄
            HWND hListBox = GetDlgItem(hwndDlg, IDC_HISTORY_LIST);
            
            // 设置字体
            HFONT hFont = CreateFontW(
                -13, 0, 0, 0, FW_NORMAL, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                CLEARTYPE_QUALITY, DEFAULT_PITCH | FF_DONTCARE,
                L"Segoe UI"
            );
            SendMessageW(hListBox, WM_SETFONT, (WPARAM)hFont, TRUE);
            
            // 填充历史记录
            const auto& records = pThis->m_historyManager.getRecords();
            
            // 倒序显示（最新的在前面）
            for (auto it = records.rbegin(); it != records.rend(); ++it) {
                std::string timeStr = HistoryManager::formatTimestamp(it->timestamp);
                std::wstring wTimeStr(timeStr.begin(), timeStr.end());
                
                // 转换消息为宽字符
                int size = MultiByteToWideChar(CP_UTF8, 0, it->message.c_str(), -1, nullptr, 0);
                std::wstring wMessage(size - 1, 0);
                MultiByteToWideChar(CP_UTF8, 0, it->message.c_str(), -1, &wMessage[0], size);
                
                // 格式化显示文本
                std::wstring displayText = L"[" + wTimeStr + L"] " + wMessage;
                SendMessageW(hListBox, LB_ADDSTRING, 0, (LPARAM)displayText.c_str());
            }
            
            // 更新统计信息
            std::wstring stats = std::wstring(Str(HistoryCount)) + std::to_wstring(records.size()) +
                                (Lang().getCurrentLanguage() == Language::Chinese ? L" 条记录" : L" records");
            SetDlgItemTextW(hwndDlg, IDC_HISTORY_COUNT, stats.c_str());
            
            // 居中对话框
            RECT rcDlg, rcParent;
            GetWindowRect(hwndDlg, &rcDlg);
            GetWindowRect(pThis->m_hwnd, &rcParent);
            
            int x = rcParent.left + (rcParent.right - rcParent.left - (rcDlg.right - rcDlg.left)) / 2;
            int y = rcParent.top + (rcParent.bottom - rcParent.top - (rcDlg.bottom - rcDlg.top)) / 2;
            
            SetWindowPos(hwndDlg, nullptr, x, y, 0, 0, SWP_NOSIZE | SWP_NOZORDER);
            
            return TRUE;
        }
        
        case WM_COMMAND:
            switch (LOWORD(wParam)) {
                case IDC_BTN_USE: {
                    // 使用选中的历史记录
                    HWND hListBox = GetDlgItem(hwndDlg, IDC_HISTORY_LIST);
                    int sel = (int)SendMessageW(hListBox, LB_GETCURSEL, 0, 0);
                    
                    if (sel != LB_ERR && pThis) {
                        // 获取选中的文本
                        int len = (int)SendMessageW(hListBox, LB_GETTEXTLEN, sel, 0);
                        if (len > 0) {
                            std::wstring text(len + 1, 0);
                            SendMessageW(hListBox, LB_GETTEXT, sel, (LPARAM)text.data());
                            
                            // 提取消息内容（去除时间戳）
                            size_t pos = text.find(L"] ");
                            if (pos != std::wstring::npos) {
                                text = text.substr(pos + 2);
                                
                                // 设置到输入框
                                std::string msg = WStringToString(text);
                                pThis->setMessageText(msg);
                                
                                EndDialog(hwndDlg, IDOK);
                            }
                        }
                    }
                    return TRUE;
                }
                
                case IDC_BTN_COPY: {
                    // 复制选中的历史记录
                    HWND hListBox = GetDlgItem(hwndDlg, IDC_HISTORY_LIST);
                    int sel = (int)SendMessageW(hListBox, LB_GETCURSEL, 0, 0);
                    
                    if (sel != LB_ERR) {
                        int len = (int)SendMessageW(hListBox, LB_GETTEXTLEN, sel, 0);
                        if (len > 0) {
                            std::wstring text(len + 1, 0);
                            SendMessageW(hListBox, LB_GETTEXT, sel, (LPARAM)text.data());
                            
                            // 提取消息内容（去除时间戳）
                            size_t pos = text.find(L"] ");
                            if (pos != std::wstring::npos) {
                                text = text.substr(pos + 2);
                            }
                            
                            // 复制到剪贴板
                            if (OpenClipboard(hwndDlg)) {
                                EmptyClipboard();
                                
                                size_t size = (text.length() + 1) * sizeof(wchar_t);
                                HGLOBAL hglb = GlobalAlloc(GMEM_MOVEABLE, size);
                                if (hglb) {
                                    wchar_t* lptstr = (wchar_t*)GlobalLock(hglb);
                                    wcscpy_s(lptstr, text.length() + 1, text.c_str());
                                    GlobalUnlock(hglb);
                                    SetClipboardData(CF_UNICODETEXT, hglb);
                                }
                                
                                CloseClipboard();
                                MessageBoxW(hwndDlg, Str(HistoryCopied), Str(HistoryCopyTitle), MB_OK | MB_ICONINFORMATION);
                            }
                        }
                    }
                    return TRUE;
                }
                
                case IDC_BTN_CLEAR_HISTORY: {
                    // 清空历史记录
                    if (pThis) {
                        int result = MessageBoxW(hwndDlg,
                                               Str(HistoryClearConfirm),
                                               Str(HistoryClearTitle),
                                               MB_YESNO | MB_ICONQUESTION);
                        if (result == IDYES) {
                            pThis->m_historyManager.clearRecords();
                            
                            // 清空列表框
                            HWND hListBox = GetDlgItem(hwndDlg, IDC_HISTORY_LIST);
                            SendMessageW(hListBox, LB_RESETCONTENT, 0, 0);
                            
                            // 更新统计
                            std::wstring emptyStats = std::wstring(Str(HistoryCount)) + L"0" +
                                                     (Lang().getCurrentLanguage() == Language::Chinese ? L" 条记录" : L" records");
                            SetDlgItemTextW(hwndDlg, IDC_HISTORY_COUNT, emptyStats.c_str());
                        }
                    }
                    return TRUE;
                }
                
                case IDCANCEL:
                    EndDialog(hwndDlg, IDCANCEL);
                    return TRUE;
                    
                case IDC_HISTORY_LIST:
                    if (HIWORD(wParam) == LBN_DBLCLK) {
                        // 双击使用选中的记录
                        SendMessageW(hwndDlg, WM_COMMAND, MAKEWPARAM(IDC_BTN_USE, 0), 0);
                    }
                    return TRUE;
            }
            break;
            
        case WM_CLOSE:
            EndDialog(hwndDlg, IDCANCEL);
            return TRUE;
    }
    
    return FALSE;
}

void MainWindow::createTrayIcon() {
    m_nid.cbSize = sizeof(NOTIFYICONDATA);
    m_nid.hWnd = m_hwnd;
    m_nid.uID = IDI_TRAY_ICON;
    m_nid.uFlags = NIF_ICON | NIF_MESSAGE | NIF_TIP;
    m_nid.uCallbackMessage = WM_TRAYICON;
    m_nid.hIcon = LoadIcon(g_hInstance, MAKEINTRESOURCE(IDI_TRAY_ICON));
    wcscpy_s(m_nid.szTip, L"VRChat OSC Sender");

    Shell_NotifyIconW(NIM_ADD, &m_nid);
    m_trayIconCreated = true;
}

void MainWindow::removeTrayIcon() {
    if (m_trayIconCreated) {
        Shell_NotifyIconW(NIM_DELETE, &m_nid);
        m_trayIconCreated = false;
    }
}

void MainWindow::showTrayMenu() {
    POINT pt;
    GetCursorPos(&pt);

    HMENU hMenu = CreatePopupMenu();
    AppendMenuW(hMenu, MF_STRING, IDM_SHOW, L"显示窗口");
    AppendMenuW(hMenu, MF_SEPARATOR, 0, nullptr);
    AppendMenuW(hMenu, MF_STRING, IDM_EXIT, L"退出");

    SetForegroundWindow(m_hwnd);
    TrackPopupMenu(hMenu, TPM_BOTTOMALIGN | TPM_LEFTALIGN, pt.x, pt.y, 0, m_hwnd, nullptr);
    DestroyMenu(hMenu);
}

LRESULT MainWindow::handleMessage(UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
        case WM_COMMAND: {
            int wmId = LOWORD(wParam);
            switch (wmId) {
                case IDC_BTN_SEND:
                    sendMessage();
                    return 0;
                case IDC_BTN_CLEAR:
                    clearMessage();
                    return 0;
                case IDC_CHECK_FIX:
                    toggleFixedMessage();
                    return 0;
                case IDC_BTN_HISTORY:
                    showHistoryWindow();
                    return 0;
                case IDM_SHOW:
                    show();
                    return 0;
                case IDM_EXIT:
                    DestroyWindow(m_hwnd);
                    return 0;
            }
            break;
        }

        case WM_TIMER:
            if (wParam == IDT_FIXED_MESSAGE) {
                onFixedMessageTimer();
            }
            return 0;

        case WM_HOTKEY:
            if (wParam == HOTKEY_TOGGLE_WINDOW) {
                toggleVisibility();
            }
            return 0;

        case WM_TRAYICON:
            if (lParam == WM_RBUTTONUP) {
                showTrayMenu();
            } else if (lParam == WM_LBUTTONDBLCLK) {
                show();
            }
            return 0;

        case WM_CLOSE:
            hide();
            return 0;

        case WM_DESTROY:
            UnregisterHotKey(m_hwnd, HOTKEY_TOGGLE_WINDOW);
            KillTimer(m_hwnd, IDT_FIXED_MESSAGE);
            removeTrayIcon();
            PostQuitMessage(0);
            return 0;

        case WM_SIZE:
            if (wParam != SIZE_MINIMIZED) {
                resizeControls();
            }
            return 0;
    }

    return DefWindowProcW(m_hwnd, msg, wParam, lParam);
}

// 编辑框子类化过程 - 处理 Ctrl+Enter 快捷键
LRESULT CALLBACK MainWindow::EditSubclassProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    MainWindow* pThis = reinterpret_cast<MainWindow*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
    
    if (msg == WM_KEYDOWN) {
        if (wParam == VK_RETURN && GetKeyState(VK_CONTROL) < 0) {
            // Ctrl+Enter: 发送消息,阻止换行
            if (pThis) {
                pThis->sendMessage();
            }
            return 0;
        }
    }
    
    // 阻止 Ctrl+Enter 的 WM_CHAR 消息,防止插入换行符
    if (msg == WM_CHAR) {
        if (wParam == '\n' && GetKeyState(VK_CONTROL) < 0) {
            return 0;
        }
    }
    
    // 调用原始窗口过程
    if (pThis && pThis->m_oldEditProc) {
        return CallWindowProc(pThis->m_oldEditProc, hwnd, msg, wParam, lParam);
    }
    
    return DefWindowProcW(hwnd, msg, wParam, lParam);
}

LRESULT CALLBACK MainWindow::WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    MainWindow* pThis = nullptr;

    if (msg == WM_NCCREATE) {
        CREATESTRUCT* pCreate = reinterpret_cast<CREATESTRUCT*>(lParam);
        pThis = reinterpret_cast<MainWindow*>(pCreate->lpCreateParams);
        SetWindowLongPtr(hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(pThis));
        pThis->m_hwnd = hwnd;
        // 对于 WM_NCCREATE，必须调用默认窗口过程来正确初始化非客户区
        return DefWindowProcW(hwnd, msg, wParam, lParam);
    } else {
        pThis = reinterpret_cast<MainWindow*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));
    }

    if (pThis) {
        return pThis->handleMessage(msg, wParam, lParam);
    }

    return DefWindowProcW(hwnd, msg, wParam, lParam);
}