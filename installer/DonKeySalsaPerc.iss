; Instalador de Windows x64 para Don-Key Salsa Perc (Inno Setup 6).
; Instala "Don Key Salsa Perc.vst3" en C:\Program Files\Common Files\VST3\
; y la app Standalone en C:\Program Files\Don-Key\Don Key Salsa Perc\.

#ifndef AppVersion
  #define AppVersion "1.4.0"
#endif
#ifndef SourceDir
  #define SourceDir "..\build\DonKeySalsaPerc_artefacts\Release"
#endif
#ifndef OutputDir
  #define OutputDir "..\dist"
#endif

[Setup]
AppId={{8E9B4B1F-5C2A-4D7E-9A11-DONKEYSALSAPERC}
AppName=Don-Key Salsa Perc
AppVersion={#AppVersion}
AppVerName=Don-Key Salsa Perc {#AppVersion}
AppPublisher=Don-Key Audio (Manuel Camargo)
AppPublisherURL=https://github.com/manueljcamargop/donkey-salsa-perc
DefaultDirName={commonpf64}\Don-Key\Don-Key Salsa Perc
DisableDirPage=yes
DirExistsWarning=no
UsePreviousAppDir=no
DisableProgramGroupPage=yes
DisableReadyPage=no
LicenseFile=..\LICENSE
OutputDir={#OutputDir}
OutputBaseFilename=Don-Key Salsa Perc {#AppVersion} (Windows x64) Instalador
Compression=lzma2
SolidCompression=yes
ArchitecturesAllowed=x64compatible
ArchitecturesInstallIn64BitMode=x64compatible
PrivilegesRequired=admin
WizardStyle=modern
UninstallDisplayName=Don-Key Salsa Perc {#AppVersion} (VST3 / Standalone)
UninstallFilesDir={commonpf64}\Don-Key\Don-Key Salsa Perc
VersionInfoCompany=Don-Key Audio
VersionInfoDescription=Instalador de Don-Key Salsa Perc
VersionInfoProductName=Don-Key Salsa Perc
VersionInfoProductVersion={#AppVersion}

[Languages]
Name: "spanish"; MessagesFile: "compiler:Languages\Spanish.isl"
Name: "english"; MessagesFile: "compiler:Default.isl"

[Files]
Source: "{#SourceDir}\VST3\Don Key Salsa Perc.vst3\*"; DestDir: "{commoncf64}\VST3\Don Key Salsa Perc.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs
Source: "{#SourceDir}\Standalone\Don Key Salsa Perc.exe"; DestDir: "{app}"; Flags: ignoreversion

[Icons]
Name: "{autoprograms}\Don-Key Audio\Don-Key Salsa Perc"; Filename: "{app}\Don Key Salsa Perc.exe"

[InstallDelete]
Type: filesandordirs; Name: "{commoncf64}\VST3\Don Key Salsa Perc.vst3"

[UninstallDelete]
Type: filesandordirs; Name: "{commoncf64}\VST3\Don Key Salsa Perc.vst3"
