Name "Crown"
OutFile "CrownSetup.exe"
InstallDir "$LOCALAPPDATA\Crown"
RequestExecutionLevel user

Page directory
Page instfiles
UninstPage uninstConfirm
UninstPage instfiles

Section
  SetOutPath "$INSTDIR"
  File "crown.exe"
  WriteUninstaller "$INSTDIR\uninstall.exe"

  ; abrir arquivos .crown com duplo clique
  WriteRegStr HKCU "Software\Classes\.crown" "" "Crown.File"
  WriteRegStr HKCU "Software\Classes\Crown.File\shell\open\command" "" '"$INSTDIR\crown.exe" "%1"'

  CreateDirectory "$SMPROGRAMS\Crown"
  CreateShortcut "$SMPROGRAMS\Crown\Desinstalar.lnk" "$INSTDIR\uninstall.exe"
SectionEnd

Section "Uninstall"
  Delete "$INSTDIR\crown.exe"
  Delete "$INSTDIR\uninstall.exe"
  RMDir "$INSTDIR"
  Delete "$SMPROGRAMS\Crown\*.lnk"
  RMDir "$SMPROGRAMS\Crown"
  DeleteRegKey HKCU "Software\Classes\.crown"
  DeleteRegKey HKCU "Software\Classes\Crown.File"
SectionEnd
