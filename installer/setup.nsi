; Single-file installer: unpacks the DLLs and runs install.ps1. Built by build.sh from dist/.
Unicode true
!include "MUI2.nsh"
!include "x64.nsh"

Name "Аԥсуа (Apswa)"
OutFile "apswa-setup.exe"
InstallDir "$PROGRAMFILES64\Apswa"
RequestExecutionLevel admin
ShowInstDetails show

!define UNINSTALL_KEY "Software\Microsoft\Windows\CurrentVersion\Uninstall\Apswa"

!define MUI_ICON "apswa.ico"
!define MUI_UNICON "apswa.ico"
!define MUI_FINISHPAGE_TEXT "Раскладка установлена. Перезагрузите компьютер, чтобы она заработала."
!insertmacro MUI_PAGE_INSTFILES
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_LANGUAGE "Russian"

; NSIS is a 32-bit program; the scripts need the native PowerShell.
!macro RunScript script
  StrCpy $1 "$SYSDIR"
  ${If} ${RunningX64}
    StrCpy $1 "$WINDIR\Sysnative"
  ${EndIf}
  ExecWait '"$1\WindowsPowerShell\v1.0\powershell.exe" -NoProfile -ExecutionPolicy Bypass -WindowStyle Hidden -File "$INSTDIR\${script}"' $0
!macroend

Section
  SetOutPath "$INSTDIR"
  File "install.ps1"
  File "uninstall.ps1"
  File /r "amd64"
  File /r "wow64"
  File /r "i386"
  WriteUninstaller "$INSTDIR\uninstall.exe"

  SetRegView 64
  WriteRegStr HKLM "${UNINSTALL_KEY}" "DisplayName" "Аԥсуа (Apswa), абхазская раскладка"
  WriteRegStr HKLM "${UNINSTALL_KEY}" "DisplayIcon" "$INSTDIR\uninstall.exe"
  WriteRegStr HKLM "${UNINSTALL_KEY}" "UninstallString" '"$INSTDIR\uninstall.exe"'
  WriteRegDWORD HKLM "${UNINSTALL_KEY}" "NoModify" 1
  WriteRegDWORD HKLM "${UNINSTALL_KEY}" "NoRepair" 1

  DetailPrint "Устанавливаю раскладку и добавляю абхазский язык..."
  !insertmacro RunScript "install.ps1"
  ${If} $0 != 0
    MessageBox MB_ICONSTOP "Установка не завершилась. Пришлите файл $INSTDIR\install.log"
    Abort "Ошибка установки (код $0)."
  ${EndIf}
  SetRebootFlag true
SectionEnd

Section "Uninstall"
  !insertmacro RunScript "uninstall.ps1"
  ${If} $0 != 0
    MessageBox MB_ICONSTOP "Не удалось удалить раскладку."
    Abort "Ошибка удаления (код $0)."
  ${EndIf}
  SetRegView 64
  DeleteRegKey HKLM "${UNINSTALL_KEY}"
  RMDir /r "$INSTDIR"
SectionEnd
