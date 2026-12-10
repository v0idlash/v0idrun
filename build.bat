@echo off
setlocal
cd /d "%~dp0"

rem TinyCC lookup: either set TCC to a full path, or put tcc.exe on PATH.
if not defined TCC set "TCC=tcc.exe"
"%TCC%" -v >nul 2>nul
if errorlevel 1 (
  echo.
  echo TinyCC ^(tcc.exe^) was not found.
  echo Install it from https://bellard.org/tcc/
  echo Then either add its folder to PATH, or set the full path:
  echo   set TCC=C:\path\to\tcc.exe
  echo.
  exit /b 1
)

if not exist "%~dp0build" mkdir "%~dp0build"
"%TCC%" -Wall -o "%~dp0build\v0idrun.exe" src\main.c -lmsimg32 -luser32 -lgdi32 -lshell32 -lkernel32 -ladvapi32 -lcomdlg32
if errorlevel 1 (
  echo Build failed.
  exit /b 1
)
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0tools\embed-icon.ps1" -Exe "%~dp0build\v0idrun.exe" -Ico "%~dp0assets\icon.ico"
if errorlevel 1 (
  echo WARNING: could not embed the EXE icon ^(the build still works^).
)
echo Build OK: build\v0idrun.exe
