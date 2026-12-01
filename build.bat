@echo off
set "VCDIR=C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Tools\MSVC\14.51.36231"
set "KITSDIR=C:\Program Files (x86)\Windows Kits\10"

set "INCLUDE=%VCDIR%\include;%KITSDIR%\Include\10.0.26100.0\ucrt;%KITSDIR%\Include\10.0.26100.0\shared;%KITSDIR%\Include\10.0.26100.0\um"
set "LIB=%VCDIR%\lib\x64;%KITSDIR%\Lib\10.0.26100.0\ucrt\x64;%KITSDIR%\Lib\10.0.26100.0\um\x64"
set "PATH=%VCDIR%\bin\Hostx64\x64;%PATH%"

:: Use the directory where this batch file lives
cd /d "%~dp0"
if not exist bin mkdir bin

echo Compiling all in one go...
cl.exe /nologo /std:c11 /I include /W3 src\utils.c src\player.c src\map.c src\monster.c src\engine.c src\main.c /Fe:bin\dungeon_crawler.exe
if %errorlevel% neq 0 (
    echo BUILD FAILED!
    exit /b 1
)
echo BUILD SUCCESSFUL!
dir bin\dungeon_crawler.exe
