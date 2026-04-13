@echo off
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat"
echo [*] 正在编译 Turbo x64 版本...
cl.exe /O2 /MT /W3 main.cpp /D "UNICODE" /D "_UNICODE" /link /SUBSYSTEM:WINDOWS,5.02 user32.lib kernel32.lib gdi32.lib gdiplus.lib advapi32.lib /OUT:USBGuard_Turbo.exe
if %errorlevel% equ 0 (
    echo [!] 编译成功！
    del main.obj >nul 2>&1
)
pause