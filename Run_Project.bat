@echo off
setlocal
cd /d "%~dp0"

set "SERVER=%~dp0server.exe"
if not exist "%SERVER%" set "SERVER=%~dp0server-executable\server.exe"

if not exist "%SERVER%" (
    echo ERROR: server.exe was not found.
    echo.
    echo Put server.exe in this project folder, or extract the
    echo server-executable ZIP into a folder named server-executable here.
    echo.
    pause
    exit /b 1
)

echo Starting Flat File Key Value Store...
start "Flat File Key Value Store Server" /D "%~dp0" "%SERVER%"

timeout /t 3 /nobreak >nul
start "" "http://localhost:8080"

echo.
echo The browser should open at http://localhost:8080
echo Keep the server window open while using the project.
echo Close the server window or press Ctrl+C there to stop it.
echo.
pause
endlocal
