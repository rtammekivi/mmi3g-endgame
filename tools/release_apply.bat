@echo off
setlocal EnableExtensions EnableDelayedExpansion

set "here=%~dp0"
if "%~2"=="" (
    echo usage: apply.bat "<stock HNav_EU_K0257_6_D1 update>" card
    exit /b 1
)
set "stock=%~f1"
set "card=%~f2"

set "xdelta=%here%xdelta3.exe"
if not exist "%xdelta%" (
    set "xdelta="
    for /f "delims=" %%x in ('where xdelta3.exe 2^>nul') do if not defined xdelta set "xdelta=%%x"
)
if not defined xdelta (
    echo xdelta3.exe not found: put it next to apply.bat ^(INSTALL.md^)
    exit /b 1
)
if exist "%card%" (
    echo !card! already exists
    exit /b 1
)

call :check "%stock%" "%here%stock.sha256" || (
    echo !stock!: not the stock HNav_EU_K0257_6_D1 update ^(the folder with metainfo2.txt, MU9307 and MU9308^)
    exit /b 1
)

for /f "usebackq tokens=1,*" %%a in ("%here%card.sha256") do (
    set "f=%%b"
    set "f=!f:/=\!"
    for %%d in ("%card%\!f!") do if not exist "%%~dpd" mkdir "%%~dpd"
    if exist "%here%patches\!f!.xdelta" (
        "%xdelta%" -d -s "%stock%\!f!" "%here%patches\!f!.xdelta" "%card%\!f!" || exit /b 1
    ) else (
        copy /y "%stock%\!f!" "%card%\!f!" > nul || exit /b 1
    )
)

call :check "%card%" "%here%card.sha256" || (
    echo !card!: does not match card.sha256
    exit /b 1
)
echo %card%: copy its contents to the root of an empty FAT32 SD card
exit /b 0

:check
for /f "usebackq tokens=1,*" %%a in ("%~2") do (
    set "f=%%b"
    set "f=!f:/=\!"
    if not exist "%~1\!f!" (
        echo !f!: missing
        exit /b 1
    )
    set "h="
    for /f "skip=1 delims=" %%h in ('certutil -hashfile "%~1\!f!" SHA256') do if not defined h set "h=%%h"
    set "h=!h: =!"
    if /i not "!h!"=="%%a" (
        echo !f!: FAILED
        exit /b 1
    )
)
exit /b 0
