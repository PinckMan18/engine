#define MyAppName "Forge3D"
#define MyAppVersion "0.2.0"
#define MyAppPublisher "Forge3D Project"
#define MyAppExeName "Forge3D.exe"

[Setup]
AppId={{A6D6E7C1-9C14-4E53-9E61-4E0C83D3F021}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppPublisher={#MyAppPublisher}
DefaultDirName={autopf}\Forge3D
DefaultGroupName=Forge3D
UninstallDisplayIcon={app}\{#MyAppExeName}
OutputDir=..\release
OutputBaseFilename=Forge3D-Setup-{#MyAppVersion}-x64
ArchitecturesInstallIn64BitMode=x64
ArchitecturesAllowed=x64
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
PrivilegesRequired=admin

[Files]
Source: "..\build\bin\Release\Forge3D.exe"; DestDir: "{app}"; Flags: ignoreversion

[Icons]
Name: "{group}\Forge3D"; Filename: "{app}\{#MyAppExeName}"
Name: "{autodesktop}\Forge3D"; Filename: "{app}\{#MyAppExeName}"; Tasks: desktopicon

[Tasks]
Name: "desktopicon"; Description: "Create a desktop shortcut"; GroupDescription: "Additional shortcuts:"; Flags: unchecked

[Run]
Filename: "{app}\{#MyAppExeName}"; Description: "Launch Forge3D"; Flags: postinstall nowait skipifsilent
