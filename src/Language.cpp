#include "Language.h"

LanguageManager& LanguageManager::getInstance() {
    static LanguageManager instance;
    return instance;
}

LanguageManager::LanguageManager()
    : m_currentLanguage(Language::English)
{
    initializeStrings();
    detectSystemLanguage();
}

LanguageManager::~LanguageManager() {
}

void LanguageManager::detectSystemLanguage() {
    // 获取系统默认语言
    LANGID langId = GetUserDefaultUILanguage();
    WORD primaryLang = PRIMARYLANGID(langId);
    
    // 如果是中文,使用中文
    if (primaryLang == LANG_CHINESE) {
        m_currentLanguage = Language::Chinese;
    } else {
        m_currentLanguage = Language::English;
    }
}

void LanguageManager::setLanguage(Language lang) {
    m_currentLanguage = lang;
}

const wchar_t* LanguageManager::getString(StringID id) const {
    const auto& strings = (m_currentLanguage == Language::Chinese) ? m_chineseStrings : m_englishStrings;
    
    auto it = strings.find(id);
    if (it != strings.end()) {
        return it->second.c_str();
    }
    
    return L"";
}

void LanguageManager::initializeStrings() {
    // 英文字符串
    m_englishStrings[StringID::WindowTitle] = L"VRChat OSC Message Sender";
    m_englishStrings[StringID::GroupBoxTitle] = L"Input: Alt+X to show/hide";
    m_englishStrings[StringID::BtnSend] = L"Send (Ctrl+Enter)";
    m_englishStrings[StringID::BtnClear] = L"Clear";
    m_englishStrings[StringID::CheckFix] = L"Pin Message";
    m_englishStrings[StringID::BtnHistory] = L"History";
    m_englishStrings[StringID::StatusReady] = L"Ready - Alt+X to show/hide";
    m_englishStrings[StringID::StatusInputMessage] = L"Please enter message";
    m_englishStrings[StringID::StatusTruncated] = L"Message truncated to 144 chars";
    m_englishStrings[StringID::StatusSent] = L"Sent: ";
    m_englishStrings[StringID::StatusSendFailed] = L"Send failed";
    m_englishStrings[StringID::StatusCleared] = L"Cleared";
    m_englishStrings[StringID::StatusFixedMessage] = L"Pinned: ";
    m_englishStrings[StringID::StatusCancelFixed] = L"Unpinned message";
    m_englishStrings[StringID::StatusInputFixFirst] = L"Please enter message to pin";
    m_englishStrings[StringID::HistoryTitle] = L"History";
    m_englishStrings[StringID::HistoryCount] = L"Total: ";
    m_englishStrings[StringID::HistoryNoRecords] = L"No history records";
    m_englishStrings[StringID::HistoryBtnUse] = L"Use";
    m_englishStrings[StringID::HistoryBtnCopy] = L"Copy";
    m_englishStrings[StringID::HistoryBtnClear] = L"Clear";
    m_englishStrings[StringID::HistoryBtnClose] = L"Close";
    m_englishStrings[StringID::HistoryCopied] = L"Copied to clipboard";
    m_englishStrings[StringID::HistoryCopyTitle] = L"Info";
    m_englishStrings[StringID::HistoryClearConfirm] = L"Clear all history?";
    m_englishStrings[StringID::HistoryClearTitle] = L"Confirm";
    m_englishStrings[StringID::TrayShow] = L"Show Window";
    m_englishStrings[StringID::TrayExit] = L"Exit";
    m_englishStrings[StringID::TrayTooltip] = L"VRChat OSC Sender";
    m_englishStrings[StringID::AlreadyRunning] = L"VRChat OSC Sender is already running!\n\nActivating existing window.";
    m_englishStrings[StringID::AlreadyRunningTitle] = L"Notice";
    m_englishStrings[StringID::ErrorCreateWindow] = L"Failed to create window (Error: %lu)";
    m_englishStrings[StringID::ErrorTitle] = L"Error";
    
    // 中文字符串
    m_chineseStrings[StringID::WindowTitle] = L"VRChat OSC 消息发送器";
    m_chineseStrings[StringID::GroupBoxTitle] = L"输入框：Alt+X 快捷呼出/隐藏";
    m_chineseStrings[StringID::BtnSend] = L"发送消息 (Ctrl+Enter)";
    m_chineseStrings[StringID::BtnClear] = L"清空";
    m_chineseStrings[StringID::CheckFix] = L"固定消息";
    m_chineseStrings[StringID::BtnHistory] = L"历史记录";
    m_chineseStrings[StringID::StatusReady] = L"就绪 - Alt+X 快捷呼出/隐藏";
    m_chineseStrings[StringID::StatusInputMessage] = L"请输入消息内容";
    m_chineseStrings[StringID::StatusTruncated] = L"消息已截断为144字符";
    m_chineseStrings[StringID::StatusSent] = L"已发送: ";
    m_chineseStrings[StringID::StatusSendFailed] = L"发送失败";
    m_chineseStrings[StringID::StatusCleared] = L"已清空消息";
    m_chineseStrings[StringID::StatusFixedMessage] = L"已固定消息: ";
    m_chineseStrings[StringID::StatusCancelFixed] = L"已取消固定消息";
    m_chineseStrings[StringID::StatusInputFixFirst] = L"请先输入要固定的消息";
    m_chineseStrings[StringID::HistoryTitle] = L"历史记录";
    m_chineseStrings[StringID::HistoryCount] = L"共 ";
    m_chineseStrings[StringID::HistoryNoRecords] = L"暂无历史记录";
    m_chineseStrings[StringID::HistoryBtnUse] = L"使用";
    m_chineseStrings[StringID::HistoryBtnCopy] = L"复制";
    m_chineseStrings[StringID::HistoryBtnClear] = L"清空";
    m_chineseStrings[StringID::HistoryBtnClose] = L"关闭";
    m_chineseStrings[StringID::HistoryCopied] = L"已复制到剪贴板";
    m_chineseStrings[StringID::HistoryCopyTitle] = L"提示";
    m_chineseStrings[StringID::HistoryClearConfirm] = L"确定要清空所有历史记录吗？";
    m_chineseStrings[StringID::HistoryClearTitle] = L"确认";
    m_chineseStrings[StringID::TrayShow] = L"显示窗口";
    m_chineseStrings[StringID::TrayExit] = L"退出";
    m_chineseStrings[StringID::TrayTooltip] = L"VRChat OSC Sender";
    m_chineseStrings[StringID::AlreadyRunning] = L"VRChat OSC 消息发送器已经在运行中!\n\n已为您激活现有窗口。";
    m_chineseStrings[StringID::AlreadyRunningTitle] = L"提示";
    m_chineseStrings[StringID::ErrorCreateWindow] = L"无法创建主窗口 (错误代码: %lu)";
    m_chineseStrings[StringID::ErrorTitle] = L"错误";
}