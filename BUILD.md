# 编译说明

本文档详细说明如何编译VRChat OSC消息发送器（C++ Win32版本）。

## 环境要求

### 必需软件
- **CMake 3.16+** - [下载地址](https://cmake.org/download/)
- **Windows 10/11** 操作系统
- **编译器**（选择其一）：
  - Visual Studio 2019/2022（推荐）
  - MinGW-w64

### Windows SDK
- Windows 10 SDK或更高版本
- 包含在Visual Studio安装中，或单独下载

## 编译步骤

### 方法一：使用Visual Studio（推荐）

#### 1. 安装Visual Studio
下载并安装 [Visual Studio 2022 Community](https://visualstudio.microsoft.com/zh-hans/downloads/)

安装时选择以下工作负载：
- "使用C++的桌面开发"
- 确保包含"Windows 10 SDK"

#### 2. 使用CMake配置项目

打开命令提示符（CMD）或PowerShell，进入项目目录：

```bash
cd "g:\DEV F\VRC\vrc-osc消息发送器\C++"

# 创建构建目录
mkdir build
cd build

# 配置项目（64位）
cmake .. -G "Visual Studio 17 2022" -A x64

# 或配置32位版本
cmake .. -G "Visual Studio 17 2022" -A Win32
```

#### 3. 编译项目

```bash
# 编译Release版本
cmake --build . --config Release

# 或编译Debug版本
cmake --build . --config Debug
```

#### 4. 运行程序

```bash
# Release版本
.\bin\Release\VRChatOSCSender.exe

# Debug版本
.\bin\Debug\VRChatOSCSender.exe
```

### 方法二：使用MinGW-w64

#### 1. 安装MinGW-w64
下载并安装 [MinGW-w64](https://www.mingw-w64.org/downloads/)

推荐使用 [MSYS2](https://www.msys2.org/) 安装：

```bash
# 在MSYS2终端中安装MinGW-w64
pacman -S mingw-w64-x86_64-gcc
pacman -S mingw-w64-x86_64-cmake
```

#### 2. 配置和编译

```bash
cd "g:\DEV F\VRC\vrc-osc消息发送器\C++"

# 创建构建目录
mkdir build
cd build

# 配置项目
cmake .. -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release

# 编译
cmake --build .
```

#### 3. 运行程序

```bash
.\bin\VRChatOSCSender.exe
```

### 方法三：使用Visual Studio Code

#### 1. 安装扩展
在VS Code中安装以下扩展：
- C/C++ (Microsoft)
- CMake Tools (Microsoft)

#### 2. 配置CMake套件
1. 按 `Ctrl+Shift+P` 打开命令面板
2. 输入 "CMake: Select a Kit"
3. 选择已安装的编译器（如Visual Studio 2022或GCC）

#### 3. 配置和编译
1. 按 `Ctrl+Shift+P`，输入 "CMake: Configure"
2. 按 `F7` 或点击底部状态栏的"生成"按钮

#### 4. 运行程序
点击底部状态栏的"运行"按钮或按 `Shift+F5`

## 常见问题

### 问题1：CMake找不到编译器
**解决方案**：
- 确保已安装Visual Studio或MinGW-w64
- 将编译器路径添加到系统PATH环境变量
- 使用 `-G` 参数明确指定生成器

### 问题2：链接错误（找不到ws2_32.lib）
**解决方案**：
- 确保已安装Windows SDK
- 检查CMakeLists.txt中是否正确链接了ws2_32库

### 问题3：编译时出现Unicode相关错误
**解决方案**：
- 确保源文件以UTF-8编码保存
- 在MSVC中，CMakeLists.txt已添加`/utf-8`编译选项

### 问题4：无法找到resource.rc
**解决方案**：
- 确保src/resource.rc文件存在
- 如果使用MinGW，可能需要windres工具

### 问题5：运行时缺少DLL
**解决方案**：
- Release版本通常静态链接，不需要额外DLL
- 如果使用MinGW，可能需要将MinGW的DLL复制到exe旁边

## 清理构建文件

```bash
# 删除build目录
cd ..
rmdir /s /q build

# 或在Linux/MSYS2中
rm -rf build
```

## 生成安装包

使用CMake的安装功能：

```bash
cd build
cmake --build . --config Release --target install
```

## 调试技巧

### 使用Visual Studio调试
1. 打开build目录中的.sln文件
2. 设置VRChatOSCSender为启动项目
3. 按F5开始调试

### 使用GDB调试（MinGW）
```bash
gdb ./bin/VRChatOSCSender.exe
```

## 性能优化

### Release版本优化选项
CMakeLists.txt已配置以下优化：
- MSVC: `/O2`（最大速度优化）
- GCC: `-O3`（激进优化）

### 减小可执行文件大小
在CMakeLists.txt中添加：
```cmake
if(CMAKE_BUILD_TYPE STREQUAL "Release")
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} /OPT:REF /OPT:ICF")
endif()
```

## 技术支持

如遇到其他问题，请检查：
1. CMake版本是否满足要求（3.16+）
2. 编译器版本是否兼容
3. Windows SDK是否正确安装
4. 源代码文件是否完整

---

**最后更新时间**: 2024-12-05