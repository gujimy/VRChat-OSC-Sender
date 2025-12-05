@echo off
chcp 65001 >nul
echo ========================================
echo 清理构建文件
echo ========================================
echo.

if exist build (
    echo 正在删除 build 目录...
    rmdir /s /q build
    echo [完成] build 目录已删除
) else (
    echo [提示] build 目录不存在，无需清理
)

echo.
echo 清理完成！
echo.
pause