@echo off
setlocal EnableExtensions
:: Request elevated rights through Windows UAC; do not silently bypass prompts.
fltmc >nul 2>&1
if errorlevel 1 (
  powershell.exe -NoProfile -Command "Start-Process -FilePath '%~f0' -Verb RunAs"
  exit /b
)
echo Restoring hidden drive display policies...
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%~dp0Restore_C.ps1"
set "EXITCODE=%ERRORLEVEL%"
echo.
if not "%EXITCODE%"=="0" echo Operation completed with errors. Error code: %EXITCODE%
pause
exit /b %EXITCODE%
