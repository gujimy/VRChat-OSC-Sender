#ifndef HISTORYMANAGER_H
#define HISTORYMANAGER_H

#include <string>
#include <vector>
#include <ctime>

struct HistoryRecord {
    std::string message;
    time_t timestamp;
    
    HistoryRecord() : timestamp(0) {}
    HistoryRecord(const std::string& msg, time_t time)
        : message(msg), timestamp(time) {}
};

class HistoryManager {
public:
    HistoryManager();
    ~HistoryManager();

    // 添加历史记录
    void addRecord(const std::string& message);
    
    // 获取所有历史记录
    const std::vector<HistoryRecord>& getRecords() const;
    
    // 清空历史记录
    void clearRecords();
    
    // 设置最大记录数
    void setMaxRecords(size_t max);
    
    // 获取最大记录数
    size_t maxRecords() const;
    
    // 格式化时间戳为字符串
    static std::string formatTimestamp(time_t timestamp);

private:
    std::vector<HistoryRecord> m_records;
    size_t m_maxRecords;
};

#endif // HISTORYMANAGER_H