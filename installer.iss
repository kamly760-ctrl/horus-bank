[Setup]
AppName=Horus Bank
AppVersion=1.0
AppPublisher=Yusif Kamel
AppCopyright=Made by Yusif Kamel
DefaultDirName={autopf}\HorusBank
DefaultGroupName=Horus Bank
OutputDir=output
OutputBaseFilename=HorusBank-Setup
SetupIconFile=assets\icon.ico
WizardSmallImageFile=assets\wizard.bmp
UninstallDisplayIcon={app}\HorusBank.exe
ArchitecturesInstallIn64BitMode=x64compatible
[Files]
Source: "dist\*"; DestDir: "{app}"; Flags: recursesubdirs
[Icons]
Name: "{group}\Horus Bank"; Filename: "{app}\HorusBank.exe"
Name: "{autodesktop}\Horus Bank"; Filename: "{app}\HorusBank.exe"
