#define AppName "Studentų rezultatų apdorojimo programa"
#define AppVersion "3.0"
#define AppPublisher "VU"
#define AppExeName "programa.exe"

[Setup]
AppId={{4C4D8A75-C4E4-4B46-9DA7-5B05D0E30330}
AppName={#AppName}
AppVersion={#AppVersion}
AppPublisher={#AppPublisher}
DefaultDirName={autopf}\VU\Vardenis-Pavardenis
DefaultGroupName=VU\Vardenis-Pavardenis
DisableProgramGroupPage=yes
OutputDir=output
OutputBaseFilename=Setup-v3.0
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
PrivilegesRequired=admin
ArchitecturesAllowed=x64os
ArchitecturesInstallIn64BitMode=x64os
UninstallDisplayName={#AppName} v{#AppVersion}
Uninstallable=yes
SetupLogging=yes

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[Files]
Source: "..\build\programa.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "..\build\balai.dll"; DestDir: "{app}"; Flags: ignoreversion

[Icons]
Name: "{group}\Studentų rezultatų apdorojimo programa"; Filename: "{app}\{#AppExeName}"; WorkingDir: "{app}"
Name: "{autodesktop}\Studentų rezultatų apdorojimo programa"; Filename: "{app}\{#AppExeName}"; WorkingDir: "{app}"; Tasks: desktopicon

[Tasks]
Name: "desktopicon"; Description: "Sukurti nuorodą darbalaukyje"; GroupDescription: "Papildomos nuorodos:"; Flags: checkedonce
