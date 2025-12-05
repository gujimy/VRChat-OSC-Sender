cmake_minimum_required(VERSION 3.16)
project(VRChatOSCSender VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 源文件
set(SOURCES
    src/main.cpp
    src/OSCClient.cpp
    src/HistoryManager.cpp
    src/MainWindow.cpp
    src/Language.cpp
)

# 头文件
set(HEADERS
    src/OSCClient.h
    src/HistoryManager.h
    src/MainWindow.h
    src/Language.h
    src/resource.h
)

# 资源文件
set(RESOURCES
    src/resource.rc
)

# 创建可执行文件
add_executable(${PROJECT_NAME} WIN32 ${SOURCES} ${HEADERS} ${RESOURCES})

# 链接Windows库
target_link_libraries(${PROJECT_NAME} PRIVATE
    ws2_32      # WinSock2
    comctl32    # Common Controls
    user32      # User Interface
    gdi32       # Graphics Device Interface
    shell32     # Shell API (托盘图标)
)

# 设置编译选项
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /W4 /utf-8)
    # 设置子系统为Windows GUI
    set_target_properties(${PROJECT_NAME} PROPERTIES
        LINK_FLAGS "/SUBSYSTEM:WINDOWS"
    )
else()
    target_compile_options(${PROJECT_NAME} PRIVATE -Wall -Wextra)
endif()

# 添加Unicode支持
target_compile_definitions(${PROJECT_NAME} PRIVATE
    UNICODE
    _UNICODE
    WIN32_LEAN_AND_MEAN
)

# 设置输出目录
set_target_properties(${PROJECT_NAME} PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin
)

# 安装规则
install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION bin
)

# 为资源编译器添加包含目录，以帮助它找到 resource.h
target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src)