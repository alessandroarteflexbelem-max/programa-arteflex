@echo off
setlocal
cd /d "%~dp0"
where cl.exe >nul 2>nul || (echo Abra o x64 Native Tools Command Prompt for VS. & exit /b 1)
if not exist build mkdir build
python tools\embed-icon.py || exit /b 1
pushd src
rc.exe /nologo /fo ..\build\installer.res installer.rc || (popd & exit /b 1)
cl.exe /nologo /TC /c /O2 /GS- /Zl /Oi- /W4 /utf-8 /Fo..\build\installer.obj installer.c
if errorlevel 1 (popd & exit /b 1)
popd
link.exe /nologo /NOLOGO /NODEFAULTLIB /ENTRY:entry /SUBSYSTEM:WINDOWS /MACHINE:X64 /DYNAMICBASE /NXCOMPAT /HIGHENTROPYVA /MANIFEST:NO /OUT:build\ARTEFLEX_PRO_Instalador_Windows_x64.exe build\installer.obj build\installer.res kernel32.lib shell32.lib user32.lib ole32.lib advapi32.lib
if errorlevel 1 exit /b 1
echo Compilado. O executavel permanece sem assinatura digital.
endlocal
