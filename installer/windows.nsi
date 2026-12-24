; Pati setup for Windows. Build: makensis -DSRC=<folder with Pati.vst3 and PatiFX.vst3> installer/windows.nsi
Unicode true
!include MUI2.nsh
!include x64.nsh
!include LogicLib.nsh
!include FileFunc.nsh
!include nsDialogs.nsh
!define VERSION "1.1.1"
!define UNINST "Software\Microsoft\Windows\CurrentVersion\Uninstall\Pati"
Name "Pati ${VERSION}"
OutFile "${OUT}"
RequestExecutionLevel admin
SetCompressor /SOLID lzma
BrandingText "Pati - made by Doğucan Ali Aslantürk"
VIProductVersion "1.1.1.0"
VIAddVersionKey "ProductName" "Pati"
VIAddVersionKey "FileDescription" "Pati VST3 setup"
VIAddVersionKey "FileVersion" "${VERSION}"
VIAddVersionKey "LegalCopyright" "(c) 2026 Doğucan Ali Aslantürk (W3RDD)"
ManifestDPIAware true
InstallDir "$COMMONFILES64\VST3\" ; the trailing backslash stops NSIS from adding \VST3 to a folder the user picks
Icon "art\pati.ico"
XPStyle on

; look: paper, ink and red, as in the plugin
!define PAPER E7E1D3
!define INK 152A31
!define RED EC542C
!define MUI_ICON "art\pati.ico"
!define MUI_UNICON "art\pati.ico"
!define MUI_BGCOLOR ${PAPER}
!define MUI_TEXTCOLOR ${INK}
!define MUI_HEADERIMAGE
!define MUI_HEADERIMAGE_RIGHT
!define MUI_HEADERIMAGE_BITMAP "art\header.bmp"
!define MUI_HEADERIMAGE_BITMAP_STRETCH AspectFitHeight
!define MUI_HEADERIMAGE_UNBITMAP "art\header.bmp"
!define MUI_WELCOMEFINISHPAGE_BITMAP "art\welcome.bmp"
!define MUI_WELCOMEFINISHPAGE_BITMAP_STRETCH FitControl
!define MUI_LICENSEPAGE_BGCOLOR "FFFAF0"
!define MUI_INSTFILESPAGE_COLORS "${INK} FFFAF0"
!define MUI_INSTFILESPAGE_PROGRESSBAR "smooth"
!define MUI_CUSTOMFUNCTION_GUIINIT PaintFrame
!define MUI_CUSTOMFUNCTION_UNGUIINIT un.PaintFrame
!define MUI_ABORTWARNING
!define MUI_WELCOMEPAGE_TITLE "$(WEL_T)"
!define MUI_WELCOMEPAGE_TEXT "$(WEL)"
!insertmacro MUI_PAGE_WELCOME
!define MUI_PAGE_CUSTOMFUNCTION_SHOW PaintPage
!insertmacro MUI_PAGE_LICENSE "${LIC}"
!define MUI_PAGE_CUSTOMFUNCTION_SHOW PaintPage
!define MUI_PAGE_CUSTOMFUNCTION_LEAVE CheckDir
!define MUI_DIRECTORYPAGE_TEXT_TOP "$(DIR_TOP)"
!define MUI_DIRECTORYPAGE_TEXT_DESTINATION "$(DIR_BOX)"
!insertmacro MUI_PAGE_DIRECTORY
!define MUI_PAGE_CUSTOMFUNCTION_SHOW PaintProgress
!insertmacro MUI_PAGE_INSTFILES
!define MUI_PAGE_CUSTOMFUNCTION_SHOW SwapCat
!define MUI_FINISHPAGE_TITLE "$(DONE_T)"
!define MUI_FINISHPAGE_TEXT "$(DONE)"
!insertmacro MUI_PAGE_FINISH
!define MUI_PAGE_CUSTOMFUNCTION_SHOW un.PaintPage
!insertmacro MUI_UNPAGE_CONFIRM
!define MUI_PAGE_CUSTOMFUNCTION_SHOW un.PaintProgress
!insertmacro MUI_UNPAGE_INSTFILES
!insertmacro MUI_LANGUAGE "English"
!insertmacro MUI_LANGUAGE "Turkish"
LangString WEL_T ${LANG_ENGLISH} "Pati is asleep on your pad"
LangString WEL_T ${LANG_TURKISH} "Pati pad'inin üstünde uyuyor"
LangString WEL ${LANG_ENGLISH} "This installs Pati (riser instrument) and Pati FX (insert effect), version ${VERSION}.$\r$\n$\r$\nClose your DAW first, then click Next.$\r$\n$\r$\nmade by Doğucan Ali Aslantürk"
LangString WEL ${LANG_TURKISH} "Pati (riser enstrümanı) ve Pati FX (insert efekt) ${VERSION} kurulacak.$\r$\n$\r$\nÖnce DAW'ını kapat, sonra İleri'ye bas.$\r$\n$\r$\nmade by Doğucan Ali Aslantürk"
LangString DIR_TOP ${LANG_ENGLISH} "Choose where the VST3 plugins go. The suggested folder is the one Cubase, Ableton Live and Reaper scan by default. If you pick another one, add it to the VST3 paths in your DAW."
LangString DIR_TOP ${LANG_TURKISH} "VST3 plugin'lerinin kurulacağı klasörü seç. Önerilen klasörü Cubase, Ableton Live ve Reaper kendiliğinden tarar. Başka klasör seçersen onu DAW'ının VST3 yollarına da ekle."
LangString DIR_BOX ${LANG_ENGLISH} "VST3 folder"
LangString DIR_BOX ${LANG_TURKISH} "VST3 klasörü"
LangString NODIR ${LANG_ENGLISH} "Pati cannot be installed inside a .vst3 folder. Choose the folder above it."
LangString NODIR ${LANG_TURKISH} "Pati bir .vst3 klasörünün içine kurulamaz. Bir üst klasörü seç."
LangString DONE_T ${LANG_ENGLISH} "Pati is installed"
LangString DONE_T ${LANG_TURKISH} "Pati kuruldu"
LangString DONE ${LANG_ENGLISH} "Restart your DAW or rescan plugins. Pati is an instrument, Pati FX is an insert effect."
LangString DONE ${LANG_TURKISH} "DAW'ını yeniden başlat veya plugin'leri yeniden tarat. Pati enstrüman, Pati FX insert efekttir."
LangString X64 ${LANG_ENGLISH} "Pati needs 64-bit Windows."
LangString X64 ${LANG_TURKISH} "Pati 64-bit Windows gerektirir."
LangString BUSY ${LANG_ENGLISH} "Pati is in use. Close your DAW and try again."
LangString BUSY ${LANG_TURKISH} "Pati şu an kullanımda. DAW'ını kapatıp tekrar dene."

Var Cat
Var Old ; folder of the previous install

!macro CHECK DIR N
  ; the DLL cannot be opened for writing while a host has it loaded
  ${If} ${FileExists} "${DIR}\${N}.vst3\Contents\x86_64-win\${N}.vst3"
    ClearErrors
    FileOpen $0 "${DIR}\${N}.vst3\Contents\x86_64-win\${N}.vst3" a
    ${If} ${Errors}
      MessageBox MB_OK|MB_ICONEXCLAMATION "$(BUSY)" /SD IDOK
      Abort "$(BUSY)"
    ${EndIf}
    FileClose $0
  ${EndIf}
!macroend

!macro PAINT un
Function ${un}PaintFrame
  SetCtlColors $HWNDPARENT ${INK} ${PAPER}
  GetDlgItem $0 $HWNDPARENT 1028 ; branding text
  SetCtlColors $0 ${INK} ${PAPER}
  GetDlgItem $0 $HWNDPARENT 1256
  SetCtlColors $0 ${INK} ${PAPER}
FunctionEnd
Function ${un}PaintPage
  FindWindow $1 "#32770" "" $HWNDPARENT
  SetCtlColors $1 ${INK} ${PAPER}
  StrCpy $2 0
  ${Do}
    FindWindow $2 "Static" "" $1 $2
    ${If} $2 = 0
      ${ExitDo}
    ${EndIf}
    SetCtlColors $2 ${INK} ${PAPER}
  ${Loop}
  GetDlgItem $2 $1 1020 ; group box around the folder field
  ${If} $2 <> 0
    System::Call 'uxtheme::SetWindowTheme(p r2, w " ", w " ")'
    SetCtlColors $2 ${INK} ${PAPER}
  ${EndIf}
FunctionEnd
Function ${un}PaintProgress
  Call ${un}PaintPage
  GetDlgItem $2 $1 1004
  System::Call 'uxtheme::SetWindowTheme(p r2, w " ", w " ")'
  SendMessage $2 0x409 0 0x2C54EC  ; PBM_SETBARCOLOR, BGR
  SendMessage $2 0x2001 0 0xB1C1C8 ; PBM_SETBKCOLOR
FunctionEnd
!macroend
!insertmacro PAINT ""
!insertmacro PAINT "un."

Function SwapCat ; the cat wakes up once everything is in place
  SetOutPath $PLUGINSDIR
  File "art\finish.bmp"
  ${NSD_SetStretchedImage} $mui.FinishPage.Image "$PLUGINSDIR\finish.bmp" $Cat
FunctionEnd

Function CheckDir
  ${GetFileExt} "$INSTDIR" $0
  ${If} $0 == "vst3"
    ${GetFileName} "$INSTDIR" $1
    ${If} $1 != "vst3"
      MessageBox MB_OK|MB_ICONEXCLAMATION "$(NODIR)"
      Abort
    ${EndIf}
  ${EndIf}
FunctionEnd

Function .onInit
  ${IfNot} ${RunningX64}
    MessageBox MB_OK|MB_ICONSTOP "$(X64)" /SD IDOK
    Abort
  ${EndIf}
  SetRegView 64
  ReadRegStr $Old HKLM "Software\W3RDD\Pati" "VST3Folder"
  ${If} $INSTDIR == "$COMMONFILES64\VST3\" ; anything else is a /D= folder from the command line
  ${OrIf} $INSTDIR == "$COMMONFILES64\VST3"
    ${If} $Old != ""
      StrCpy $INSTDIR $Old
    ${EndIf}
  ${EndIf}
FunctionEnd
Function un.onInit
  SetRegView 64
  ReadRegStr $Old HKLM "Software\W3RDD\Pati" "VST3Folder"
  ${If} $Old == ""
    StrCpy $Old "$COMMONFILES64\VST3"
  ${EndIf}
FunctionEnd

Section
  ; no trailing backslash from here on
  GetFullPathName $1 "$INSTDIR"
  ${If} $1 != "" ; empty when the folder does not exist yet
    StrCpy $INSTDIR $1
  ${EndIf}
  StrCpy $0 $INSTDIR 1 -1
  ${If} $0 == "\"
    StrCpy $INSTDIR $INSTDIR -1
  ${EndIf}
  !insertmacro CHECK "$INSTDIR" Pati
  !insertmacro CHECK "$INSTDIR" PatiFX
  ${If} $Old != ""
  ${AndIf} $Old != $INSTDIR ; moved: two copies of one plugin confuse hosts
    !insertmacro CHECK "$Old" Pati
    !insertmacro CHECK "$Old" PatiFX
    RMDir /r "$Old\Pati.vst3"
    RMDir /r "$Old\PatiFX.vst3"
  ${EndIf}
  SetOutPath "$INSTDIR\Pati.vst3"
  File /r "${SRC}\Pati.vst3\*"
  SetOutPath "$INSTDIR\PatiFX.vst3"
  File /r "${SRC}\PatiFX.vst3\*"
  WriteRegStr HKLM "Software\W3RDD\Pati" "VST3Folder" "$INSTDIR"
  SetOutPath "$PROGRAMFILES64\Pati"
  File "${SRC}\LICENSE"
  File "art\pati.ico"
  File "${SRC}\KURULUM_WINDOWS.txt"
  File /r "${SRC}\licenses"
  WriteUninstaller "$PROGRAMFILES64\Pati\Uninstall.exe"
  WriteRegStr HKLM "${UNINST}" "DisplayName" "Pati (VST3)"
  WriteRegStr HKLM "${UNINST}" "DisplayVersion" "${VERSION}"
  WriteRegStr HKLM "${UNINST}" "DisplayIcon" "$PROGRAMFILES64\Pati\pati.ico"
  WriteRegStr HKLM "${UNINST}" "InstallLocation" "$INSTDIR"
  WriteRegStr HKLM "${UNINST}" "Publisher" "Doğucan Ali Aslantürk (W3RDD)"
  WriteRegStr HKLM "${UNINST}" "UninstallString" '"$PROGRAMFILES64\Pati\Uninstall.exe"'
  WriteRegDWORD HKLM "${UNINST}" "NoModify" 1
  WriteRegDWORD HKLM "${UNINST}" "NoRepair" 1
SectionEnd

Section Uninstall
  !insertmacro CHECK "$Old" Pati
  !insertmacro CHECK "$Old" PatiFX
  SetOutPath "$TEMP"
  RMDir /r "$Old\Pati.vst3"
  RMDir /r "$Old\PatiFX.vst3"
  Delete "$PROGRAMFILES64\Pati\pati.ico"
  DeleteRegKey HKLM "Software\W3RDD\Pati"
  Delete "$PROGRAMFILES64\Pati\LICENSE"
  Delete "$PROGRAMFILES64\Pati\KURULUM_WINDOWS.txt"
  RMDir /r "$PROGRAMFILES64\Pati\licenses"
  Delete "$PROGRAMFILES64\Pati\Uninstall.exe"
  RMDir "$PROGRAMFILES64\Pati"
  DeleteRegKey HKLM "${UNINST}"
SectionEnd
