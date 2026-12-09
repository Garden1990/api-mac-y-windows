[Setup]
AppName=API 2500-X Lilac Pro v3
AppVersion=3.5.0
DefaultDirName={commoncf64}\VST3
DefaultGroupName=API 2500-X Lilac Pro
OutputDir=installer_out
OutputBaseFilename=Instalar_API_2500X_LilacPro_v3_Win64
Compression=lzma2
SolidCompression=yes
ArchitecturesInstallIn64BitMode=x64compatible
DisableDirPage=no
DisableProgramGroupPage=yes
WizardStyle=modern

[Languages]
Name: "spanish"; MessagesFile: "compiler:Languages\Spanish.isl"

[Files]
Source: "dist\API 2500-X Lilac Pro v3.vst3\*"; DestDir: "{app}\API 2500-X Lilac Pro v3.vst3"; Flags: ignoreversion recursesubdirs createallsubdirs

[Icons]
Name: "{group}\Desinstalar API 2500-X Lilac Pro v3"; Filename: "{uninstallexe}"
