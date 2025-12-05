#include "HistoryManager.h"
#include <algorithm>

HistoryManager::HistoryManager()
    : m_maxRecords(50)
{
}

HistoryManager::~HistoryManager() {
}

void HistoryManager::addRecord(const std::string& message) {
    if (message.empty()) {
        return;
    }
    
    // 避免重复添加相同的消息（检查最后一条记录）
    if (!m_records.empty() && m_records.back().message == message) {
        return;
    }
    
    time_t now = time(nullptr);
    HistoryRecord record(message, now);
    
    m_records.push_back(record);
    
    // 限制记录数量
    while (m_records.size() > m_maxRecords) {
        m_records.erase(m_records.begin());
    }
}

const std::vector<HistoryRecord>& HistoryManager::getRecords() const {
    return m_records;
}

void HistoryManager::clearRecords() {
    m_records.clear();
}

void HistoryManager::setMaxRecords(size_t max) {
    if (max > 0) {
        m_maxRecords = max;
        
        // 如果当前记录数超过新的最大值，移除多余的记录
        while (m_records.size() > m_maxRecords) {
            m_records.erase(m_records.begin());
        }
    }
}

size_t HistoryManager::maxRecords() const {
    return m_maxRecords;
}

std::string HistoryManager::formatTimestamp(time_t timestamp) {
    char buffer[64];
    struct tm timeinfo;
    localtime_s(&timeinfo, &timestamp);
    strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", &timeinfo);
    return std::string(buffer);
}