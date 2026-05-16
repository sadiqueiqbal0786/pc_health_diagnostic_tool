#define MyAppName "PC Health Diagnostics"
#define MyAppVersion "0.1.0"
#define MyAppPublisher "OpenAI Codex"
#define MyAppExeName "pc_health_diagnostic_tool.exe"

[Setup]
AppName={#MyAppName}
AppVersion={#MyAppVersion}
DefaultDirName={autopf}\{#MyAppName}
DefaultGroupName={#MyAppName}
OutputDir=output
OutputBaseFilename=pc_health_diagnostics_setup
Compression=lzma
SolidCompression=yes

[Files]
Source: "..\..\build\windows\x64\runner\Debug\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{group}\{#MyAppName}"; Filename: "{app}\{#MyAppExeName}"
Name: "{group}\Uninstall {#MyAppName}"; Filename: "{uninstallexe}"
