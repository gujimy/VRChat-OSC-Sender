@echo off
chcp 65001 >nul
echo ========================================
echo VRChat OSC 消息发送器 - 自动编译脚本
echo ========================================
echo.

REM 设置Visual Studio路径
set "VS_PATH=D:\Visual Studio\2022\Community"
set "VS_IDE_PATH=%VS_PATH%\Common7\IDE"
set "VCVARS_PATH=%VS_PATH%\VC\Auxiliary\Build\vcvars64.bat"

REM 检查Visual Studio是否存在
if not exist "%VCVARS_PATH%" (
    echo [错误] 未找到Visual Studio 2022
    echo 请检查路径: %VS_PATH%
    pause
    exit /b 1
)

echo [1/5] 设置Visual Studio环境变量...
call "%VCVARS_PATH%"
if errorlevel 1 (
    echo [错误] 无法设置Visual Studio环境变量
    pause
    exit /b 1
)

echo [2/5] 创建构建目录...
if not exist build (
    mkdir build
)
cd build

echo [3/5] 配置CMake项目...
cmake .. -G "Visual Studio 17 2022" -A x64
if errorlevel 1 (
    echo [错误] CMake配置失败
    cd ..
    pause
    exit /b 1
)

echo [4/5] 编译Release版本...
cmake --build . --config Release
if errorlevel 1 (
    echo [错误] 编译失败
    cd ..
    pause
    exit /b 1
)

echo [5/5] 编译完成！
echo.
echo ========================================
echo 编译成功！
echo [文件位置] build\bin\Release\VRChatOSCSender.exe
echo ========================================
echo.

cd ..

REM 询问是否运行程序
set /p run_choice="是否立即运行程序？(Y/N): "
if /i "%run_choice%"=="Y" (
    echo.
    echo 正在启动程序...
    start "" "build\bin\Release\VRChatOSCSender.exe"
) else (
    echo.
    echo 可以手动运行: build\bin\Release\VRChatOSCSender.exe
)

echo.
pause