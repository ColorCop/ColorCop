; Inno Setup script for Color Cop
#include "version.iss"

[Setup]
AppID={{197A931D-2802-405D-B53E-67DF09D5BE2E}}
AppName=Color Cop
AppVersion={#AppVersionStr}
AppVerName=Color Cop {#AppVersionStr}
AppPublisher=Jay Prall
AppPublisherURL=https://colorcop.net
AppSupportURL=https://colorcop.net
AppUpdatesURL=https://colorcop.net
DefaultDirName={commonpf32}\ColorCop
DefaultGroupName=Color Cop
LicenseFile=..\..\LICENSE.txt
InfoBeforeFile=..\ReadMe.txt
OutputDir=..\Output
OutputBaseFilename=colorcop-setup
SetupIconFile=..\Res\idr_main.ico
Compression=lzma
SolidCompression=yes
VersionInfoVersion={#AppVersionStr}
MinVersion=10.0
CloseApplications=yes
DisableDirPage=yes
DisableProgramGroupPage=yes
DisableReadyPage=yes

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "{cm:CreateDesktopIcon}"; Flags: unchecked

[Files]
Source: "..\ReadMe.txt"; DestDir: "{app}"
Source: "..\Release\ColorCop.exe"; DestDir: "{app}"
Source: "..\packaging\ColorCop.chm"; DestDir: "{app}"
Source: "..\..\LICENSE.txt"; DestDir: "{app}"

; --- VC++ Runtime bundling ---
; Place vc_redist.x86.exe next to this .iss file (in /installer)
Source: "vc_redist.x86.exe"; DestDir: "{tmp}"; Flags: deleteafterinstall

[INI]
Filename: "{app}\ColorCop.url"; Section: "InternetShortcut"; Key: "URL"; String: "https://colorcop.net/"

[Icons]
Name: "{group}\Color Cop"; Filename: "{app}\ColorCop.exe"
Name: "{group}\Website"; Filename: "{app}\ColorCop.url"
Name: "{commondesktop}\Color Cop"; Filename: "{app}\ColorCop.exe"; Tasks: desktopicon

[Run]
; Install VC++ runtime if missing or older than the v145 runtime floor
Filename: "{tmp}\vc_redist.x86.exe"; \
    Parameters: "/install /quiet /norestart"; \
    StatusMsg: "Installing Microsoft Visual C++ Runtime..."; \
    Flags: waituntilterminated; \
    Check: NeedsVCRuntime

Filename: "{app}\ColorCop.exe"; Description: "{cm:LaunchProgram,Color Cop}"; Flags: nowait postinstall skipifsilent

[UninstallDelete]
Type: files; Name: "{app}\ColorCop.url"

[Code]
const
  VC_RUNTIME_X86_KEY = 'SOFTWARE\Microsoft\VisualStudio\14.0\VC\Runtimes\x86';
  MIN_VC_MAJOR = 14;
  MIN_VC_MINOR = 52;
  MIN_VC_BLD = 37029;

function IsVcRuntimeAtLeast(Major, Minor, Bld: Cardinal): Boolean;
begin
  if Major <> MIN_VC_MAJOR then
  begin
    Result := Major > MIN_VC_MAJOR;
    exit;
  end;

  if Minor <> MIN_VC_MINOR then
  begin
    Result := Minor > MIN_VC_MINOR;
    exit;
  end;

  Result := Bld >= MIN_VC_BLD;
end;

function NeedsVCRuntime: Boolean;
var
  Installed, Major, Minor, Bld: Cardinal;
begin
  Installed := 0;
  Major := 0;
  Minor := 0;
  Bld := 0;

  // Microsoft's official detection key for the v14 (2015-2026) x86 VC++ runtime
  if not RegQueryDWordValue(HKLM, VC_RUNTIME_X86_KEY, 'Installed', Installed) or (Installed <> 1) then
  begin
    Result := True;
    exit;
  end;

  if not RegQueryDWordValue(HKLM, VC_RUNTIME_X86_KEY, 'Major', Major) or
     not RegQueryDWordValue(HKLM, VC_RUNTIME_X86_KEY, 'Minor', Minor) or
     not RegQueryDWordValue(HKLM, VC_RUNTIME_X86_KEY, 'Bld', Bld) then
  begin
    Result := True;
    exit;
  end;

  Result := not IsVcRuntimeAtLeast(Major, Minor, Bld);
end;
