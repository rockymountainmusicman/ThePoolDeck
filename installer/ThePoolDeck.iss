; Inno Setup script, built by the CI workflow (see .github/workflows/build.yml)
[Setup]
AppId={{5C0E8B14-92A3-4F6D-8E71-B3D4A6F20C58}
AppName=The Pool Deck EQ
AppVersion=0.1.0
AppPublisher=uFx
DefaultDirName={autopf}\The Pool Deck EQ
DisableProgramGroupPage=yes
SourceDir=..
OutputDir=installer\Output
OutputBaseFilename=ThePoolDeck-Setup
Compression=lzma2
SolidCompression=yes
ArchitecturesAllowed=x64
ArchitecturesInstallIn64BitMode=x64
PrivilegesRequired=admin

[Types]
Name: "full"; Description: "Full installation"
Name: "custom"; Description: "Custom installation"; Flags: iscustom

[Components]
Name: "vst3"; Description: "VST3 plugin"; Types: full custom; Flags: fixed
Name: "standalone"; Description: "Standalone application"; Types: full

[Files]
Source: "dist\VST3\The Pool Deck EQ.vst3\*"; DestDir: "{commoncf64}\VST3\The Pool Deck EQ.vst3"; Flags: recursesubdirs createallsubdirs ignoreversion; Components: vst3
Source: "dist\Standalone\The Pool Deck EQ.exe"; DestDir: "{app}"; Flags: ignoreversion skipifsourcedoesntexist; Components: standalone

[Icons]
Name: "{autoprograms}\The Pool Deck EQ"; Filename: "{app}\The Pool Deck EQ.exe"; Components: standalone
