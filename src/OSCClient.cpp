#include "OSCClient.h"
#include <ws2tcpip.h>
#include <cstring>

#pragma comment(lib, "ws2_32.lib")

OSCClient::OSCClient()
    : m_socket(INVALID_SOCKET)
    , m_host("127.0.0.1")
    , m_port(9000)
    , m_initialized(false)
{
    ZeroMemory(&m_serverAddr, sizeof(m_serverAddr));
}

OSCClient::~OSCClient() {
    cleanup();
}

bool OSCClient::initialize() {
    if (m_initialized) {
        return true;
    }

    // 初始化WinSock
    WSADATA wsaData;
    int result = WSAStartup(MAKEWORD(2, 2), &wsaData);
    if (result != 0) {
        return false;
    }

    // 创建UDP套接字
    m_socket = socket(AF_INET, SOCK_DGRAM, IPPROTO_UDP);
    if (m_socket == INVALID_SOCKET) {
        WSACleanup();
        return false;
    }

    // 设置服务器地址
    m_serverAddr.sin_family = AF_INET;
    m_serverAddr.sin_port = htons(m_port);
    inet_pton(AF_INET, m_host.c_str(), &m_serverAddr.sin_addr);

    m_initialized = true;
    return true;
}

void OSCClient::cleanup() {
    if (m_socket != INVALID_SOCKET) {
        closesocket(m_socket);
        m_socket = INVALID_SOCKET;
    }
    
    if (m_initialized) {
        WSACleanup();
        m_initialized = false;
    }
}

void OSCClient::setServerAddress(const std::string& host, unsigned short port) {
    m_host = host;
    m_port = port;
    
    if (m_initialized) {
        m_serverAddr.sin_port = htons(m_port);
        inet_pton(AF_INET, m_host.c_str(), &m_serverAddr.sin_addr);
    }
}

bool OSCClient::sendChatMessage(const std::string& message, bool immediate) {
    if (!m_initialized) {
        if (!initialize()) {
            return false;
        }
    }

    if (message.empty()) {
        return false;
    }

    // 限制消息长度为144字符（VRChat限制）
    std::string trimmedMessage = message.substr(0, 144);

    // 构建OSC消息包
    std::vector<char> oscData = buildOSCMessage("/chatbox/input", trimmedMessage, immediate);

    // 发送UDP数据包
    int sent = sendto(m_socket, oscData.data(), static_cast<int>(oscData.size()), 0,
                      (sockaddr*)&m_serverAddr, sizeof(m_serverAddr));

    return sent == static_cast<int>(oscData.size());
}

std::vector<char> OSCClient::buildOSCMessage(const std::string& address,
                                              const std::string& message,
                                              bool immediate) {
    std::vector<char> buffer;

    // 1. 添加OSC地址
    appendOSCString(buffer, address);

    // 2. 添加类型标签 ",sT" 或 ",sF" (字符串 + 布尔值)
    std::string typeTag = immediate ? ",sT" : ",sF";
    appendOSCString(buffer, typeTag);

    // 3. 添加消息字符串
    appendOSCString(buffer, message);

    // 注意：布尔值在OSC中通过类型标签表示（T=true, F=false），不需要额外数据

    return buffer;
}

void OSCClient::appendOSCString(std::vector<char>& buffer, const std::string& str) {
    // 添加字符串内容
    buffer.insert(buffer.end(), str.begin(), str.end());

    // 添加null终止符
    buffer.push_back('\0');

    // 填充到4字节对齐
    appendPadding(buffer, str.length() + 1);
}

void OSCClient::appendPadding(std::vector<char>& buffer, size_t dataSize) {
    // 计算需要填充的字节数以达到4字节对齐
    size_t padding = (4 - (dataSize % 4)) % 4;
    
    // 添加null填充字节
    for (size_t i = 0; i < padding; ++i) {
        buffer.push_back('\0');
    }
}