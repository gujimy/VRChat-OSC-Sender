#ifndef RESOURCE_H
#define RESOURCE_H

// 控件ID定义
#define IDC_EDIT_MESSAGE        1001
#define IDC_BTN_SEND           1002
#define IDC_BTN_CLEAR          1003
#define IDC_CHECK_FIX          1004
#define IDC_BTN_HISTORY        1005
#define IDC_STATUS_BAR         1006

// 对话框ID
#define IDD_HISTORY_DIALOG     1100

// 历史记录对话框控件ID
#define IDC_HISTORY_LIST       2001
#define IDC_BTN_USE            2002
#define IDC_BTN_COPY           2003
#define IDC_BTN_CLEAR_HISTORY  2004
#define IDC_HISTORY_COUNT      2005

// 菜单和加速键ID
#define IDM_EXIT               3001
#define IDM_SHOW               3002
#define IDM_ABOUT              3003

// 托盘图标ID
#define IDI_TRAY_ICON          4001
#define WM_TRAYICON            (WM_USER + 1)

// 定时器ID
#define IDT_FIXED_MESSAGE      5001

// 全局快捷键ID
#define HOTKEY_TOGGLE_WINDOW   6001

// 窗口类名
#define WND_CLASS_NAME         L"VRChatOSCSenderClass"
#define HISTORY_CLASS_NAME     L"VRChatHistoryClass"

#endif // RESOURCE_H
