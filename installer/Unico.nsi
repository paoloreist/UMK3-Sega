Unicode true
ManifestSupportedOS all
RequestExecutionLevel user
SetCompressor zlib
SetDatablockOptimize on
!include "MUI2.nsh"
!include "LogicLib.nsh"
!include "FileFunc.nsh"
!include "nsDialogs.nsh"
!include "x64.nsh"
!include "config.nsh"
!ifdef QA_TAG
  !define DESKROOT "$TEMP\umk3-qa-menu-${QA_TAG}\Desktop"
  !define REGKEY "Software\UMK3-Port-QA\${QA_TAG}"
  !define MENUROOT "$TEMP\umk3-qa-menu-${QA_TAG}"
!else
  !define DESKROOT "$DESKTOP"
  !define REGKEY "Software\Microsoft\Windows\CurrentVersion\Uninstall\UMK3PortNativoPCBeta1"
  !define MENUROOT "$SMPROGRAMS\UMK3 Port Nativo PC Beta 1"
!endif
VIProductVersion "${FILEVERSION}"
VIAddVersionKey "ProductName" "UMK3 Port Nativo PC Beta 1"
VIAddVersionKey "FileDescription" "Instalador de UMK3 Port Nativo PC Beta 1"
VIAddVersionKey "FileVersion" "${VERSION}"
VIAddVersionKey "LegalCopyright" "Ver archivos de licencias incluidos"
Name "UMK3 Port Nativo PC Beta 1 · 1.0.0.10 · Windows x64 · Sin ROM"
OutFile "${OUTFILE}"
Icon "${STAGE}\umk3.ico"
UninstallIcon "${STAGE}\umk3.ico"
InstallDir "$LOCALAPPDATA\Programs\UMK3 Port Nativo PC Beta 1"
InstallDirRegKey HKCU "${REGKEY}" "InstallLocation"
ShowInstDetails show
ShowUninstDetails show
Var Rom
Var RomEdit
Var RegMode
Var WantSound
Var Playing
Var MusicCheck
Var Status
Var MusicFile
Var MusicModule
Var SetupLock

!define MUI_ABORTWARNING
!ifdef HAY_REPORTES
  !define MUI_FINISHPAGE_TEXT "Abrí Jugar UMK3 (con registro local) desde Inicio. La beta usa el intérprete si aparece una ruta pendiente y registra su dirección en tu PC. Podés exportarla desde Reportes de UMK3. F10 abre los controles."
!else
  !define MUI_FINISHPAGE_TEXT "Abrí UMK3 Port Nativo PC Beta 1 desde el escritorio o Inicio. El manual y Desinstalar UMK3 están en Inicio. F10 abre los controles."
!endif
!insertmacro MUI_PAGE_WELCOME
Page custom AssetPage LeaveAssetPage
!define MUI_PAGE_CUSTOMFUNCTION_LEAVE CheckTarget
!insertmacro MUI_PAGE_DIRECTORY
!insertmacro MUI_PAGE_INSTFILES
!define MUI_FINISHPAGE_SHOWREADME "$INSTDIR\Manual.pdf"
!define MUI_FINISHPAGE_SHOWREADME_TEXT "Abrir el manual de juego"
!define MUI_FINISHPAGE_SHOWREADME_NOTCHECKED
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_LANGUAGE "Spanish"

Function .onInit
  Call LockSetup
  ${IfNot} ${RunningX64}
    IfSilent +2
    MessageBox MB_OK|MB_ICONSTOP "Esta beta necesita Windows de 64 bits."
    SetErrorLevel 5
    Abort
  ${EndIf}
  SetShellVarContext current
  StrCpy $WantSound 1
  StrCpy $RegMode 1
  StrCpy $Playing 0
  StrCpy $MusicModule 0
  ${GetParameters} $1
  ClearErrors
  ${GetOptions} $1 "/SINACCESOS" $2
  ${IfNot} ${Errors}
    StrCpy $RegMode 0
  ${EndIf}
  InitPluginsDir
  SetOutPath "$PLUGINSDIR"
  ClearErrors
  File "${TOOL}\MusicaInstalador.exe"
  IfErrors helper_error
  StrCpy $Rom ""
  ${GetParameters} $1
  ClearErrors
  ${GetOptions} $1 "/ROM=" $Rom
  ClearErrors
  Return
  helper_error:
  SetErrorLevel 7
  Abort
FunctionEnd

!macro LOCK_SETUP PREFIX
Function ${PREFIX}LockSetup
  System::Call 'kernel32::CreateMutexW(p 0, i 0, w "Local\UMK3PortNativoPCBeta1Setup") p .r0 ?e'
  Pop $1
  StrCpy $SetupLock $0
  ${If} $0 == 0
  ${OrIf} $1 == 183
    IfSilent +2
    MessageBox MB_OK|MB_ICONEXCLAMATION "Ya se está instalando o desinstalando UMK3 en esta sesión."
    SetErrorLevel 9
    Abort
  ${EndIf}
FunctionEnd
!macroend
!insertmacro LOCK_SETUP ""
!insertmacro LOCK_SETUP "un."

Function un.onInit
  Call un.LockSetup
FunctionEnd

Function AssetPage
  Call StopMusic
  !insertmacro MUI_HEADER_TEXT "ROM original y música" "Elegí tu copia de Ultimate Mortal Kombat 3 (USA) para Sega Genesis."
  nsDialogs::Create 1018
  Pop $0
  ${NSD_CreateLabel} 0 4u 100% 25u "Usá tu archivo .bin original de 4 MiB. Se prepararán las copias locales para el juego y Fightcade. La ROM no está incluida."
  Pop $0
  ${NSD_CreateText} 0 36u 75% 14u "$Rom"
  Pop $RomEdit
  ${NSD_CreateButton} 76% 36u 24% 14u "Examinar..."
  Pop $0
  ${NSD_OnClick} $0 BrowseRom
  ${NSD_CreateCheckbox} 0 66u 100% 15u "Reproducir música de mi ROM durante la instalación"
  Pop $MusicCheck
  ${If} $WantSound == 1
    ${NSD_Check} $MusicCheck
  ${EndIf}
  ${NSD_CreateLabel} 0 99u 100% 24u ""
  Pop $Status
  nsDialogs::Show
FunctionEnd

Function BrowseRom
  Pop $0
  nsDialogs::SelectFileDialog open "" "ROM de Genesis (*.bin)|*.bin|Todos los archivos|*.*"
  Pop $0
  ${If} $0 != ""
    ${NSD_SetText} $RomEdit $0
  ${EndIf}
FunctionEnd

Function ValidateRom
  StrCpy $0 4
  ClearErrors
  ${If} $Rom != ""
    ExecWait '"$PLUGINSDIR\MusicaInstalador.exe" validar "$Rom"' $0
  ${EndIf}
  IfErrors invalid_rom
  StrCmp $0 0 valid
  invalid_rom:
  IfSilent +2
  MessageBox MB_OK|MB_ICONEXCLAMATION "Seleccioná la ROM original de Ultimate Mortal Kombat 3 para Sega Genesis (USA), en formato .bin de 4 MiB."
  SetErrorLevel 4
  Abort
  valid:
FunctionEnd

Function LeaveAssetPage
  ${NSD_GetText} $RomEdit $Rom
  ${NSD_GetState} $MusicCheck $WantSound
  Call ValidateRom
  Call StopMusic
  ${If} $Rom != ""
  ${AndIf} $WantSound == 1
    StrCpy $MusicFile "$PLUGINSDIR\instalacion.wav"
    ${NSD_SetText} $Status "Preparando música desde tu ROM..."
    Banner::show /NOUNLOAD "Preparando música desde tu ROM..."
    SetOutPath "$PLUGINSDIR\audio"
    File "${STAGE}\UMK3Prototype.exe"
    File "${STAGE}\SDL2.dll"
    ExecWait '"$PLUGINSDIR\MusicaInstalador.exe" musica "$Rom" "$PLUGINSDIR\audio\UMK3Prototype.exe" "$MusicFile"' $1
    Banner::destroy
    ${If} $1 == 0
      System::Call 'kernel32::LoadLibraryW(w "winmm.dll") p .r2'
      StrCpy $MusicModule $2
      System::Call 'winmm::PlaySoundW(w "$MusicFile", p 0, i 0x2000B) i .r1'
      StrCpy $Playing $1
    ${EndIf}
    ${If} $Playing == 0
      MessageBox MB_OK|MB_ICONINFORMATION "La instalación continuará en silencio. Windows no pudo reproducir la música en este equipo."
    ${EndIf}
  ${EndIf}
FunctionEnd

Function StopMusic
  ${If} $Playing != 0
    System::Call 'winmm::PlaySoundW(p 0, p 0, i 0)'
    StrCpy $Playing 0
  ${EndIf}
  ${If} $MusicModule != 0
    System::Call 'kernel32::FreeLibrary(p $MusicModule)'
    StrCpy $MusicModule 0
  ${EndIf}
FunctionEnd

Function .onGUIEnd
  Call StopMusic
  ${If} $SetupLock != 0
    System::Call 'kernel32::CloseHandle(p $SetupLock)'
  ${EndIf}
FunctionEnd

Function un.onGUIEnd
  ${If} $SetupLock != 0
    System::Call 'kernel32::CloseHandle(p $SetupLock)'
  ${EndIf}
FunctionEnd

Function CheckTarget
  ${GetRoot} "$INSTDIR" $0
  ${If} $INSTDIR == "$0"
  ${OrIf} $INSTDIR == "$0\"
    Goto invalid
  ${EndIf}
  IfFileExists "$INSTDIR\*.*" 0 accepted
  ReadINIStr $0 "$INSTDIR\instalacion-umk3.ini" "Paquete" "ID"
  StrCmp $0 "UMK3-PortNativoPC-Beta1" accepted
  ReadINIStr $0 "$INSTDIR\datos-umk3.ini" "Paquete" "ID"
  StrCmp $0 "UMK3-PortNativoPC-Beta1" accepted
  FindFirst $1 $2 "$INSTDIR\*.*"
  loop:
    StrCmp $2 "" empty
    StrCmp $2 "." next
    StrCmp $2 ".." next
    FindClose $1
    Goto invalid
  next:
    FindNext $1 $2
    Goto loop
  empty:
    FindClose $1
  accepted:
    Return
  invalid:
    IfSilent +2
    MessageBox MB_OK|MB_ICONEXCLAMATION "Elegí una carpeta vacía o una instalación anterior de UMK3 Port Nativo PC Beta 1."
    SetErrorLevel 6
    Abort
FunctionEnd

!macro CHECK_IN_USE PREFIX
Function ${PREFIX}CheckInUse
  Exch $0
  IfFileExists "$0" 0 released
  System::Call 'kernel32::CreateFileW(w r0, i 0x40000000, i 0, p 0, i 3, i 0x80, p 0) p .r1'
  StrCmp $1 -1 busy
  System::Call 'kernel32::CloseHandle(p r1)'
  released:
    Pop $0
    Return
  busy:
    IfSilent +2
    MessageBox MB_OK|MB_ICONEXCLAMATION "Cerrá UMK3 y el cliente de Fightcade para continuar."
    SetErrorLevel 8
    Abort
FunctionEnd
!macroend
!insertmacro CHECK_IN_USE ""
!insertmacro CHECK_IN_USE "un."
!macro REQUIRE_RELEASED PREFIX
  Push "$INSTDIR\FC2\runtime\pythonw.exe"
  Call ${PREFIX}CheckInUse
  Push "$INSTDIR\red_fc\UMK3Controls.exe"
  Call ${PREFIX}CheckInUse
  Push "$INSTDIR\red_fc\UMK3Prototype.exe"
  Call ${PREFIX}CheckInUse
  Push "$INSTDIR\FC2\Fightcade\fc2-electron\fc2-electron.exe"
  Call ${PREFIX}CheckInUse
  Push "$INSTDIR\runtime\pythonw.exe"
  Call ${PREFIX}CheckInUse
  Push "$INSTDIR\UMK3Launcher.exe"
  Call ${PREFIX}CheckInUse
  Push "$INSTDIR\UMK3Prototype.exe"
  Call ${PREFIX}CheckInUse
  Push "$INSTDIR\UMK3Controls.exe"
  Call ${PREFIX}CheckInUse
  Push "$INSTDIR\Reportes\UMK3Prototype.exe"
  Call ${PREFIX}CheckInUse
  Push "$INSTDIR\Reportes\ReportesUMK3.exe"
  Call ${PREFIX}CheckInUse
  Push "$INSTDIR\SDL2.dll"
  Call ${PREFIX}CheckInUse
  Push "$INSTDIR\Reportes\SDL2.dll"
  Call ${PREFIX}CheckInUse
!macroend

Section "Juego"
  Call CheckTarget
  Call ValidateRom
  !insertmacro REQUIRE_RELEASED ""
  SetOverwrite on
  ClearErrors
  SetOutPath "$INSTDIR"
  WriteINIStr "$INSTDIR\instalacion-umk3.ini" "Paquete" "ID" "UMK3-PortNativoPC-Beta1"
  WriteINIStr "$INSTDIR\instalacion-umk3.ini" "Paquete" "Estado" "preparando"
  WriteUninstaller "$INSTDIR\Desinstalar UMK3.exe"
  IfErrors failed
  !include "instalar-archivos.nsh"
  IfErrors failed
  ${If} $Rom != ""
    SetOutPath "$INSTDIR"
    ClearErrors
    ExecWait '"$INSTDIR\runtime\python.exe" -I -B "$INSTDIR\recursos.py" "$Rom"' $1
    IfErrors failed
    StrCmp $1 0 +2
    Goto failed
    StrCpy $Rom "$INSTDIR\FC2\games\mortal_kombat\UMK3-USA-Original.bin"
    FileOpen $0 "$INSTDIR\assets.instalando" w
    FileWriteUTF16LE /BOM $0 "[Assets]$\r$\nROM=$Rom$\r$\n"
    FileClose $0
    System::Call 'kernel32::MoveFileExW(w "$INSTDIR\assets.instalando", w "$INSTDIR\assets.ini", i 9) i .r1'
    StrCmp $1 0 failed
  ${EndIf}
  SetOutPath "$INSTDIR"
  WriteINIStr "$INSTDIR\instalacion-umk3.ini" "Paquete" "Version" "${VERSION}"
  WriteINIStr "$INSTDIR\instalacion-umk3.ini" "Paquete" "Estado" "completa"
  IfErrors failed
  Delete "$INSTDIR\datos-umk3.ini"
  Delete "$INSTDIR\Desinstalar.exe"
  ClearErrors
  ${If} $RegMode == 1
    CreateDirectory "${MENUROOT}"
    !ifdef QA_TAG
      CreateDirectory "${DESKROOT}"
    !endif
    !ifdef HAY_REPORTES
      CreateShortCut "${MENUROOT}\Jugar UMK3 (con registro local).lnk" "$INSTDIR\Reportes\ReportesUMK3.exe" "/jugar" "$INSTDIR\umk3.ico"
      CreateShortCut "${MENUROOT}\Reportes de UMK3.lnk" "$INSTDIR\Reportes\ReportesUMK3.exe" "" "$INSTDIR\umk3.ico"
    !endif
    CreateShortCut "${MENUROOT}\UMK3 Port Nativo PC Beta 1.lnk" "$INSTDIR\UMK3Launcher.exe" "" "$INSTDIR\umk3.ico"
    CreateShortCut "${MENUROOT}\Desinstalar UMK3.lnk" "$INSTDIR\Desinstalar UMK3.exe"
    CreateShortCut "${MENUROOT}\Manual de juego.lnk" "$INSTDIR\Manual.pdf"
    CreateShortCut "${DESKROOT}\UMK3 Port Nativo PC Beta 1.lnk" "$INSTDIR\UMK3Launcher.exe" "" "$INSTDIR\umk3.ico"
    IfErrors failed
    WriteRegStr HKCU "${REGKEY}" "DisplayName" "UMK3 Port Nativo PC Beta 1"
    WriteRegStr HKCU "${REGKEY}" "DisplayVersion" "${VERSION} (Beta ${BETA})"
    WriteRegStr HKCU "${REGKEY}" "InstallLocation" "$INSTDIR"
    WriteRegStr HKCU "${REGKEY}" "DisplayIcon" "$INSTDIR\umk3.ico"
    WriteRegStr HKCU "${REGKEY}" "UninstallString" '"$INSTDIR\Desinstalar UMK3.exe"'
    WriteRegStr HKCU "${REGKEY}" "QuietUninstallString" '"$INSTDIR\Desinstalar UMK3.exe" /S'
    WriteRegDWORD HKCU "${REGKEY}" "NoModify" 1
    WriteRegDWORD HKCU "${REGKEY}" "NoRepair" 1
  ${EndIf}
  SetErrorLevel 0
  Goto done
  failed:
  SetErrorLevel 7
  Abort "Windows no pudo completar la copia. Cerrá el juego y volvé a ejecutar el instalador."
  done:
SectionEnd

Section "Uninstall"
  SetShellVarContext current
  ReadINIStr $0 "$INSTDIR\instalacion-umk3.ini" "Paquete" "ID"
  StrCmp $0 "UMK3-PortNativoPC-Beta1" +3
  SetErrorLevel 6
  Abort
  !insertmacro REQUIRE_RELEASED "un."
  ReadRegStr $0 HKCU "${REGKEY}" "InstallLocation"
  ${If} $0 == "$INSTDIR"
    Delete "${MENUROOT}\UMK3 Port Nativo PC Beta 1.lnk"
    Delete "${MENUROOT}\Jugar UMK3 (con registro local).lnk"
    Delete "${MENUROOT}\Reportes de UMK3.lnk"
    Delete "${MENUROOT}\Desinstalar UMK3.lnk"
    Delete "${MENUROOT}\Manual de juego.lnk"
    Delete "${DESKROOT}\UMK3 Port Nativo PC Beta 1.lnk"
    !ifdef QA_TAG
      RMDir "${DESKROOT}"
    !endif
    RMDir "${MENUROOT}"
    DeleteRegKey HKCU "${REGKEY}"
  ${EndIf}
  Delete "$INSTDIR\FC2\Fightcade\emulator\fbneo\roms\megadrive\umk3u.zip"
  RMDir "$INSTDIR\FC2\Fightcade\emulator\fbneo\roms\megadrive"
  !include "quitar-archivos.nsh"
  Delete "$INSTDIR\instalacion-umk3.ini"
  Delete "$INSTDIR\Desinstalar UMK3.exe"
  Delete "$INSTDIR\datos-umk3.ini"
  RMDir "$INSTDIR"
  IfFileExists "$INSTDIR\*.*" 0 +2
  WriteINIStr "$INSTDIR\datos-umk3.ini" "Paquete" "ID" "UMK3-PortNativoPC-Beta1"
SectionEnd
