#ifndef OSCCLIENT_H
#define OSCCLIENT_H

#include <windows.h>
#include <winsock2.h>
#include <string>
#include <vector>

class OSCClient {
public:
    OSCClient();
    ~OSCClient();

    // 初始化网络
    bool initialize();
    
    // 关闭网络
    void cleanup();
    
    // 设置OSC服务器地址和端口
    void setServerAddress(const std::string& host, unsigned short port);
    
    // 发送OSC消息到VRChat聊天框
    bool sendChatMessage(const std::string& message, bool immediate = true);

private:
    // 构建OSC消息包
    std::vector<char> buildOSCMessage(const std::string& address, 
                                       const std::string& message, 
                                       bool immediate);
    
    // 添加OSC字符串到缓冲区（带4字节对齐）
    void appendOSCString(std::vector<char>& buffer, const std::string& str);
    
    // 添加4字节对齐填充
    void appendPadding(std::vector<char>& buffer, size_t dataSize);

    SOCKET m_socket;
    sockaddr_in m_serverAddr;
    std::string m_host;
    unsigned short m_port;
    bool m_initialized;
};

#endif // OSCCLIENT_H