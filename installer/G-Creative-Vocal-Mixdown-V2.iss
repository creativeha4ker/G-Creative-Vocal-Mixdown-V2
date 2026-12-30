#define MyAppName "G-Creative Vocal Mixdown V2"
#define MyAppVersion "2.0.0"
#define PluginBundle "G-Creative Vocal Mixdown.vst3"

[Setup]
AppId={{A9E5A3C2-1D74-4B52-9A6D-2F84B70C20A1}
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppPublisher=G-Creative
DefaultDirName={autopf}\G-Creative Vocal Mixdown V2
DefaultGroupName=G-Creative Vocal Mixdown V2
OutputDir=installer-output
OutputBaseFilename=G-Creative-Vocal-Mixdown-V2-Setup
Compression=lzma2
SolidCompression=yes
WizardStyle=modern
PrivilegesRequired=admin
ArchitecturesAllowed=x64
ArchitecturesInstallIn64BitMode=x64

[Files]
Source: "build\GCreativeVocalMixdown_artefacts\Release\VST3\{#PluginBundle}\*"; DestDir: "{commoncf}\VST3\{#PluginBundle}"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{group}\Uninstall G-Creative Vocal Mixdown V2"; Filename: "{uninstallexe}"
