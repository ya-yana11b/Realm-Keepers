#define MyAppName "Realm Keepers: The Lost Magic"
#define MyAppVersion "1.0.0"
#define MyAppPublisher "Yana Borysenko"
#define MyAppExeName "RealmKeepers.exe"

[Setup]
AppId=YanaBorysenko.RealmKeepers
AppName={#MyAppName}
AppVersion={#MyAppVersion}
AppPublisher={#MyAppPublisher}

DefaultDirName={autopf}\Realm Keepers
DefaultGroupName=Realm Keepers

DisableProgramGroupPage=yes
AllowNoIcons=yes

OutputDir=..\Output
OutputBaseFilename=RealmKeepers_Setup_1.0.0

SetupIconFile=RealmKeepers.ico
UninstallDisplayIcon={app}\RealmKeepers.ico
UninstallDisplayName={#MyAppName}

Compression=lzma2
SolidCompression=yes
WizardStyle=modern

PrivilegesRequired=admin
MinVersion=10.0

CloseApplications=yes
RestartApplications=no
SetupLogging=yes

[Languages]
Name: "english"; MessagesFile: "compiler:Default.isl"

[Tasks]
Name: "desktopicon"; Description: "Create a desktop shortcut"; GroupDescription: "Additional shortcuts:"; Flags: unchecked

[Files]
Source: "..\Game\*"; DestDir: "{app}"; Flags: ignoreversion recursesubdirs createallsubdirs

Source: "RealmKeepers.ico"; DestDir: "{app}"; Flags: ignoreversion

Source: "..\Redistributables\vc2010_x86.exe"; Flags: dontcopy
Source: "..\Redistributables\vc2012_x86.exe"; Flags: dontcopy
Source: "..\Redistributables\vc2013_x86.exe"; Flags: dontcopy
Source: "..\Redistributables\vc14_x86.exe"; Flags: dontcopy

[Icons]
Name: "{group}\Realm Keepers"; Filename: "{app}\{#MyAppExeName}"; WorkingDir: "{app}"; IconFilename: "{app}\RealmKeepers.ico"

Name: "{autodesktop}\Realm Keepers"; Filename: "{app}\{#MyAppExeName}"; WorkingDir: "{app}"; IconFilename: "{app}\RealmKeepers.ico"; Tasks: desktopicon

Name: "{group}\Uninstall Realm Keepers"; Filename: "{uninstallexe}"

[Run]
Filename: "{app}\{#MyAppExeName}"; Description: "Launch Realm Keepers"; WorkingDir: "{app}"; Flags: nowait postinstall skipifsilent runasoriginaluser

[Code]
var
  RuntimeRestartRequired: Boolean;

function InstallRuntime(FileName, Params, DisplayName: String): Boolean;
var
  ResultCode: Integer;
begin
  Result := False;

  WizardForm.StatusLabel.Caption :=
    'Installing ' + DisplayName + '...';

  ExtractTemporaryFile(FileName);

  if Exec(
    ExpandConstant('{tmp}\' + FileName),
    Params,
    '',
    SW_HIDE,
    ewWaitUntilTerminated,
    ResultCode
  ) then
  begin
    Log(DisplayName + ' exit code: ' + IntToStr(ResultCode));

    case ResultCode of
      0:
        Result := True;

      1638:
        Result := True;

      3010, 1641:
        begin
          RuntimeRestartRequired := True;
          Result := True;
        end;
    end;
  end;
end;

function PrepareToInstall(var NeedsRestart: Boolean): String;
begin
  Result := '';
  RuntimeRestartRequired := False;

  if not InstallRuntime(
    'vc2010_x86.exe',
    '/q /norestart',
    'Microsoft Visual C++ 2010'
  ) then
  begin
    Result := 'Microsoft Visual C++ 2010 installation failed.';
    Exit;
  end;

  if not InstallRuntime(
    'vc2012_x86.exe',
    '/quiet /norestart',
    'Microsoft Visual C++ 2012'
  ) then
  begin
    Result := 'Microsoft Visual C++ 2012 installation failed.';
    Exit;
  end;

  if not InstallRuntime(
    'vc2013_x86.exe',
    '/quiet /norestart',
    'Microsoft Visual C++ 2013'
  ) then
  begin
    Result := 'Microsoft Visual C++ 2013 installation failed.';
    Exit;
  end;

  if not InstallRuntime(
    'vc14_x86.exe',
    '/install /quiet /norestart',
    'Microsoft Visual C++ Runtime'
  ) then
  begin
    Result := 'Microsoft Visual C++ Runtime installation failed.';
    Exit;
  end;
end;

function NeedRestart(): Boolean;
begin
  Result := RuntimeRestartRequired;
end;
