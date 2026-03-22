[Setup]
AppName=MotionSyncStandalone
AppVersion=0.2.0-beta
DefaultDirName={pf}\MotionSyncStandalone
DefaultGroupName=MotionSyncStandalone
OutputDir=packaging\output
OutputBaseFilename=MotionSyncStandalone-Setup
ArchitecturesAllowed=x64
ArchitecturesInstallIn64BitMode=x64
SetupIconFile=resources\app.ico
DisableProgramGroupPage=yes

[Files]
Source: "build\Release\MotionSyncStandalone.exe"; DestDir: "{app}"; Flags: ignoreversion
Source: "config\*"; DestDir: "{app}\config"; Flags: recursesubdirs createallsubdirs
Source: "shaders\*"; DestDir: "{app}\shaders"; Flags: recursesubdirs createallsubdirs
Source: "README.md"; DestDir: "{app}"

[Dirs]
Name: "{app}\logs"

[Icons]
Name: "{autoprograms}\MotionSyncStandalone"; Filename: "{app}\MotionSyncStandalone.exe"
