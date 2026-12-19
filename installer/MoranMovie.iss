#define MyAppName "MoranMovie"
#define MyAppVersion "1.0.0"
#define MyAppPublisher "Moran Audio"
#define MyAppExeName "MoranMovie.exe"

[Setup]
AppId={{B4D5A92A-7E35-4D4D-9C51-1B5C0B8A7E21}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppPublisher={#MyAppPublisher}
DefaultDirName={autopf}\Moran Audio\MoranMovie
DefaultGroupName={#MyAppName}
ArchitecturesInstallIn64BitMode=x64
ArchitecturesAllowed=x64
OutputDir=..\release
OutputBaseFilename=MoranMovie_Setup
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
PrivilegesRequired=admin
UninstallDisplayIcon={app}\{#MyAppExeName}

[Tasks]
Name: "desktopicon"; Description: "Crear acceso directo en el escritorio"; GroupDescription: "Accesos directos:"; Flags: unchecked

[Files]
Source: "..\package\MoranMovie.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\package\*.dll"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\package\MoranMovie.vst3\*"; DestDir: "{commoncf}\VST3\MoranMovie.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{group}\MoranMovie"; Filename: "{app}\{#MyAppExeName}"
Name: "{autodesktop}\MoranMovie"; Filename: "{app}\{#MyAppExeName}"; Tasks: desktopicon

[Run]
Filename: "{app}\{#MyAppExeName}"; Description: "Abrir MoranMovie"; Flags: postinstall nowait skipifsilent
