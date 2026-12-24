; Pati setup for Windows. Build: makensis -DSRC=<folder with Pati.vst3 and PatiFX.vst3> installer/windows.nsi
Unicode true
!include MUI2.nsh
!include x64.nsh
!define VERSION "1.1.0"
!define UNINST "Software\Microsoft\Windows\CurrentVersion\Uninstall\Pati"
Name "Pati ${VERSION}"
OutFile "${OUT}"
RequestExecutionLevel admin
SetCompressor /SOLID lzma
BrandingText "Pati - made by Doğucan Ali Aslantürk"
VIProductVersion "1.1.0.0"
VIAddVersionKey "ProductName" "Pati"
VIAddVersionKey "FileDescription" "Pati VST3 setup"
VIAddVersionKey "FileVersion" "${VERSION}"
VIAddVersionKey "LegalCopyright" "(c) 2026 Doğucan Ali Aslantürk (W3RDD)"
!define MUI_ABORTWARNING
!insertmacro MUI_PAGE_WELCOME
!insertmacro MUI_PAGE_LICENSE "${LIC}"
!insertmacro MUI_PAGE_INSTFILES
!define MUI_FINISHPAGE_TITLE "$(DONE_T)"
!define MUI_FINISHPAGE_TEXT "$(DONE)"
!insertmacro MUI_PAGE_FINISH
!insertmacro MUI_UNPAGE_CONFIRM
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_LANGUAGE "English"
!insertmacro MUI_LANGUAGE "Turkish"
LangString DONE_T ${LANG_ENGLISH} "Pati is installed"
LangString DONE_T ${LANG_TURKISH} "Pati kuruldu"
LangString DONE ${LANG_ENGLISH} "Restart your DAW or rescan plugins. Pati is an instrument, Pati FX is an insert effect."
LangString DONE ${LANG_TURKISH} "DAW'ını yeniden başlat veya plugin'leri yeniden tarat. Pati enstrüman, Pati FX insert efekttir."
LangString X64 ${LANG_ENGLISH} "Pati needs 64-bit Windows."
LangString X64 ${LANG_TURKISH} "Pati 64-bit Windows gerektirir."
LangString BUSY ${LANG_ENGLISH} "Pati is in use. Close your DAW and try again."
LangString BUSY ${LANG_TURKISH} "Pati şu an kullanımda. DAW'ını kapatıp tekrar dene."

!macro CHECK N
  ; the DLL cannot be opened for writing while a host has it loaded
  IfFileExists "$COMMONFILES64\VST3\${N}.vst3\Contents\x86_64-win\${N}.vst3" 0 +7
  ClearErrors
  FileOpen $0 "$COMMONFILES64\VST3\${N}.vst3\Contents\x86_64-win\${N}.vst3" a
  IfErrors 0 +3
  MessageBox MB_OK|MB_ICONEXCLAMATION "$(BUSY)" /SD IDOK
  Abort "$(BUSY)"
  FileClose $0
!macroend

Function .onInit
  ${IfNot} ${RunningX64}
    MessageBox MB_OK|MB_ICONSTOP "$(X64)" /SD IDOK
    Abort
  ${EndIf}
  SetRegView 64
FunctionEnd
Function un.onInit
  SetRegView 64
FunctionEnd

Section
  !insertmacro CHECK Pati
  !insertmacro CHECK PatiFX
  SetOutPath "$COMMONFILES64\VST3\Pati.vst3"
  File /r "${SRC}/Pati.vst3/*"
  SetOutPath "$COMMONFILES64\VST3\PatiFX.vst3"
  File /r "${SRC}/PatiFX.vst3/*"
  SetOutPath "$PROGRAMFILES64\Pati"
  File "${SRC}/LICENSE"
  File "${SRC}/KURULUM_WINDOWS.txt"
  File /r "${SRC}/licenses"
  WriteUninstaller "$PROGRAMFILES64\Pati\Uninstall.exe"
  WriteRegStr HKLM "${UNINST}" "DisplayName" "Pati (VST3)"
  WriteRegStr HKLM "${UNINST}" "DisplayVersion" "${VERSION}"
  WriteRegStr HKLM "${UNINST}" "Publisher" "Doğucan Ali Aslantürk (W3RDD)"
  WriteRegStr HKLM "${UNINST}" "UninstallString" '"$PROGRAMFILES64\Pati\Uninstall.exe"'
  WriteRegDWORD HKLM "${UNINST}" "NoModify" 1
  WriteRegDWORD HKLM "${UNINST}" "NoRepair" 1
SectionEnd

Section Uninstall
  !insertmacro CHECK Pati
  !insertmacro CHECK PatiFX
  SetOutPath "$TEMP"
  RMDir /r "$COMMONFILES64\VST3\Pati.vst3"
  RMDir /r "$COMMONFILES64\VST3\PatiFX.vst3"
  Delete "$PROGRAMFILES64\Pati\LICENSE"
  Delete "$PROGRAMFILES64\Pati\KURULUM_WINDOWS.txt"
  RMDir /r "$PROGRAMFILES64\Pati\licenses"
  Delete "$PROGRAMFILES64\Pati\Uninstall.exe"
  RMDir "$PROGRAMFILES64\Pati"
  DeleteRegKey HKLM "${UNINST}"
SectionEnd
