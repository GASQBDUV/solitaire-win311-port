@echo off
rem Builds SOL\build\Solitaire.exe; an optional argument is another output folder.
call "C:\Program Files\Microsoft Visual Studio\2022\Community\VC\Auxiliary\Build\vcvars64.bat" >NUL 2>&1
cd /d "%~dp0..\SOL\src"
set "OUT=%~1"
if "%OUT%"=="" set "OUT=..\build"
if not exist "%OUT%" mkdir "%OUT%"
rc /nologo /fo "%OUT%\sol.res" sol.rc || exit /b 1
cl /nologo /W4 /O2 /DUNICODE /D_CRT_SECURE_NO_WARNINGS sol.c "%OUT%\sol.res" user32.lib gdi32.lib shell32.lib winmm.lib /Fo"%OUT%\sol.obj" /Fe"%OUT%\Solitaire.exe" || exit /b 1
echo BUILD OK
