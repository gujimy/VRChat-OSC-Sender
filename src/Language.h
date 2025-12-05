#ifndef LANGUAGE_H
#define LANGUAGE_H

#include <windows.h>
#include <string>
#include <map>

enum class Language {
    English,
    Chinese
};

enum class StringID {
    // 窗口标题
    WindowTitle,
    
    // 主窗口
    GroupBoxTitle,
    BtnSend,
    BtnClear,
    CheckFix,
    BtnHistory,
    StatusReady,
    
    // 状态消息
    StatusInputMessage,
    StatusTruncated,
    StatusSent,
    StatusSendFailed,
    StatusCleared,
    StatusFixedMessage,
    StatusCancelFixed,
    StatusInputFixFirst,
    
    // 历史记录对话框
    HistoryTitle,
    HistoryCount,
    HistoryNoRecords,
    HistoryBtnUse,
    HistoryBtnCopy,
    HistoryBtnClear,
    HistoryBtnClose,
    HistoryCopied,
    HistoryCopyTitle,
    HistoryClearConfirm,
    HistoryClearTitle,
    
    // 托盘菜单
    TrayShow,
    TrayExit,
    TrayTooltip,
    
    // 多开提示
    AlreadyRunning,
    AlreadyRunningTitle,
    
    // 错误消息
    ErrorCreateWindow,
    ErrorTitle
};

class LanguageManager {
public:
    static LanguageManager& getInstance();
    
    // 获取当前语言
    Language getCurrentLanguage() const { return m_currentLanguage; }
    
    // 检测并设置系统语言
    void detectSystemLanguage();
    
    // 设置语言
    void setLanguage(Language lang);
    
    // 获取字符串
    const wchar_t* getString(StringID id) const;
    
private:
    LanguageManager();
    ~LanguageManager();
    
    // 禁止拷贝
    LanguageManager(const LanguageManager&) = delete;
    LanguageManager& operator=(const LanguageManager&) = delete;
    
    void initializeStrings();
    
    Language m_currentLanguage;
    std::map<StringID, std::wstring> m_englishStrings;
    std::map<StringID, std::wstring> m_chineseStrings;
};

// 便捷宏
#define Lang() LanguageManager::getInstance()
#define Str(id) Lang().getString(StringID::id)

#endif // LANGUAGE_H