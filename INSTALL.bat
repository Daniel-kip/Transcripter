@echo off
setlocal enabledelayedexpansion
title TECHCORE HUB — Installer
color 0A

echo.
echo  +======================================================+
echo  ^|       TECHCORE HUB  --  One-Click Installer         ^|
echo  ^|       Shadow Terminal  v6.0                         ^|
echo  +======================================================+
echo.

:: ── Step 1: Check if already compiled ──────────────────────
if exist techcorehub.exe (
    echo  [+] techcorehub.exe already exists.
    echo  [~] Launching...
    echo.
    start "" techcorehub.exe
    exit /b 0
)

:: ── Step 2: Check for GCC ──────────────────────────────────
where gcc >nul 2>&1
if not errorlevel 1 goto :build

echo  [!] GCC compiler not found.
echo.
echo  You need TDM-GCC to compile TECHCORE HUB.
echo.
echo  Options:
echo    [1] Open TDM-GCC download page (you install manually)
echo    [2] Exit and install GCC yourself, then run BUILD.bat
echo.
set /p choice="  Enter 1 or 2: "

if "%choice%"=="1" (
    echo.
    echo  [~] Opening TDM-GCC download page...
    start "" "https://jmeubank.github.io/tdm-gcc/"
    echo.
    echo  After installing TDM-GCC:
    echo    1. Close this window
    echo    2. Open a NEW Command Prompt
    echo    3. Navigate to this folder
    echo    4. Run BUILD.bat
    echo.
    pause
    exit /b 0
)
exit /b 1

:build
:: ── Step 3: Compile ────────────────────────────────────────
echo  [+] GCC found. Building TECHCORE HUB...
echo.

gcc techcorehub.c -o techcorehub.exe -lpsapi -lshell32 -O2 -Wno-deprecated-declarations -Wno-unknown-pragmas

if errorlevel 1 (
    color 0C
    echo.
    echo  [!] Compilation failed. See errors above.
    echo  Try running BUILD.bat for detailed output.
    pause
    exit /b 1
)

echo.
echo  +======================================================+
echo  ^|  [+] TECHCORE HUB installed successfully!           ^|
echo  ^|                                                      ^|
echo  ^|  To launch anytime: double-click techcorehub.exe    ^|
echo  ^|  To pin: right-click .exe > Pin to taskbar          ^|
echo  +======================================================+
echo.
echo  [~] Launching now...
timeout /t 2 /nobreak >nul
start "" techcorehub.exe
exit /b 0
