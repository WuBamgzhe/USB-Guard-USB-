[Setup]
AppName=USB Guard (防拔忘助手)
AppVersion=1.0
DefaultDirName={autopf}\USBGuard
DefaultGroupName=USB Guard
OutputDir=.\Output
OutputBaseFilename=USBGuard_Setup
; 兼容 XP (5.1) 到 Win11
MinVersion=5.1
PrivilegesRequired=admin
Compression=lzma2
SolidCompression=yes
DisableProgramGroupPage=yes

[Files]
Source: "USBGuard.exe"; DestDir: "{app}"; Flags: ignoreversion

[Registry]
; 写入开机自启
Root: HKCU; Subkey: "Software\Microsoft\Windows\CurrentVersion\Run"; ValueType: string; ValueName: "USBGuard"; ValueData: """{app}\USBGuard.exe"""; Flags: uninsdeletevalue

[Run]
Filename: "{app}\USBGuard.exe"; Parameters: "/setup"; Flags: nowait postinstall skipfs