#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <windows.h>
#include <shellapi.h>
#include <string>
#include "OSCClient.h"
#include "HistoryManager.h"

// 全局实例句柄
extern HINSTANCE g_hInstance;

class MainWindow {
public:
    MainWindow();
    ~MainWindow();

    // 创建并显示主窗口
    bool create();
    
    // 显示窗口
    void show();
    
    // 隐藏窗口
    void hide();
    
    // 切换窗口显示/隐藏
    void toggleVisibility();
    
    // 获取窗口句柄
    HWND getHandle() const { return m_hwnd; }
    
    // 消息循环
    static LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

private:
    // 初始化控件
    void createControls();
    
    // 设置窗口居中偏下
    void centerWindow();
    
    // 调整控件布局
    void resizeControls();
    
    // 历史记录对话框过程
    static INT_PTR CALLBACK HistoryDialogProc(HWND hwndDlg, UINT message, WPARAM wParam, LPARAM lParam);
    
    // 发送消息
    void sendMessage();
    
    // 清空输入框
    void clearMessage();
    
    // 切换固定消息
    void toggleFixedMessage();
    
    // 显示历史记录窗口
    void showHistoryWindow();
    
    // 更新状态栏
    void updateStatus(const std::wstring& text);
    
    // 获取输入框文本
    std::string getMessageText();
    
    // 设置输入框文本
    void setMessageText(const std::string& text);
    
    // 系统托盘相关
    void createTrayIcon();
    void removeTrayIcon();
    void showTrayMenu();
    
    // 定时器回调（固定消息）
    void onFixedMessageTimer();
    
    // 处理消息
    LRESULT handleMessage(UINT msg, WPARAM wParam, LPARAM lParam);
    
    // 编辑框子类化过程
    static LRESULT CALLBACK EditSubclassProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);

    HWND m_hwnd;
    WNDPROC m_oldEditProc;
    HWND m_hEditMessage;
    HWND m_hBtnSend;
    HWND m_hBtnClear;
    HWND m_hCheckFix;
    HWND m_hBtnHistory;
    HWND m_hStatusBar;
    HWND m_hGroupBox;  // 分组框句柄
    
    OSCClient m_oscClient;
    HistoryManager m_historyManager;
    
    bool m_isFixed;
    std::string m_fixedMessage;
    bool m_isMinimized;
    
    NOTIFYICONDATA m_nid;
    bool m_trayIconCreated;
};

#endif // MAINWINDOW_H