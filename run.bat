@echo off
cd /d "%~dp0src"

echo Kompilowanie projektu...
g++ -std=c++17 main.cpp Typy.cpp Osoby.cpp Szkola.cpp Procesy.cpp -o program.exe

if %errorlevel% neq 0 (
    echo.
    echo [BLAD] Kompilacja nie powiodla sie!
    pause
    exit /b %errorlevel%
)

cls
program.exe
pause