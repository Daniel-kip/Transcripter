@echo off
setlocal
title TECHCORE HUB -- Build System v7.0
color 0A

echo.
echo  +======================================================+
echo  ^|   TECHCORE HUB  v7.0  --  Build System              ^|
echo  ^|   Full CMD + Directory Navigation Edition            ^|
echo  +======================================================+
echo.

:: ── Check for GCC ──────────────────────────────────────────
where gcc >nul 2>&1
if errorlevel 1 (
    color 0C
    echo  [ERROR] gcc not found on PATH.
    echo.
    echo    Install TDM-GCC:  https://jmeubank.github.io/tdm-gcc/
    echo    Run the installer with all defaults.
    echo.
    pause
    exit /b 1
)

echo  [+] Compiler:
gcc --version | findstr /i "gcc"
echo.

:: ── Embed icon via windres ─────────────────────────────────
set RES_OBJ=
where windres >nul 2>&1
if errorlevel 1 goto :compile_no_icon
if not exist techcorehub.ico goto :compile_no_icon
if not exist techcorehub.rc  goto :compile_no_icon

echo  [~] Compiling icon resource...
windres techcorehub.rc -o techcorehub_res.o
if errorlevel 1 goto :compile_no_icon
echo  [+] Icon compiled.
echo.
set RES_OBJ=techcorehub_res.o
goto :compile

:compile_no_icon
echo  [~] Building without icon (need windres + .ico + .rc)
echo.

:compile
echo  [~] Compiling techcorehub.c  (v7.0 - Full CMD Edition)...
echo.

gcc techcorehub.c %RES_OBJ% -o techcorehub.exe ^
    -lpsapi -lshell32 ^
    -O2 ^
    -Wno-deprecated-declarations ^
    -Wno-unknown-pragmas ^
    -Wall

if errorlevel 1 (
    color 0C
    echo.
    echo  [!] Build FAILED. See errors above.
    pause
    exit /b 1
)

if exist techcorehub_res.o del techcorehub_res.o

echo.
echo  +======================================================+
echo  ^|  [+] Build SUCCESS  --  techcorehub.exe             ^|
echo  ^|                                                      ^|
echo  ^|  NEW in v7.0:                                        ^|
echo  ^|    cd / tree  full directory navigation              ^|
echo  ^|    ping / ipconfig / netstat / tracert               ^|
echo  ^|    tasklist / taskkill / sc / reg                    ^|
echo  ^|    xcopy / robocopy / attrib / fc / findstr          ^|
echo  ^|    set / where / whoami / ver / systeminfo           ^|
echo  ^|    ANY unknown command runs via cmd.exe              ^|
echo  +======================================================+
echo.
echo  [~] Launching...
timeout /t 1 /nobreak >nul
start "" techcorehub.exe
exit /b 0
