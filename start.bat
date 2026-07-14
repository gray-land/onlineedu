@echo off
chcp 65001 >nul
cd /d "%~dp0"

set "DLL_DIR=%~dp0Qt6_dll_0"
set "PLUGIN_DIR=%~dp0"

set PATH=%DLL_DIR%;%PLUGIN_DIR%;%PATH%

set QT_PLUGIN_PATH=%PLUGIN_DIR%;%DLL_DIR%
set QML_IMPORT_PATH=%PLUGIN_DIR%/qml;%DLL_DIR%/qml
set QML2_IMPORT_PATH=%PLUGIN_DIR%/qml;%DLL_DIR%/qml

echo 正在启动在线教育平台...
start "" "build\OnlineEduPlatform.exe"
