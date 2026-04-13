@echo off
powershell -Command "$content = Get-Content 'main.cpp'; [System.IO.File]::WriteAllLines('main.cpp', $content, (New-Object System.Text.UTF8Encoding($true)))"
echo 文件编码已修复！请重新运行 build.bat。
pause