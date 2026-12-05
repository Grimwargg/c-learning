
@echo OFF

SETLOCAL

REM %1 = Platform %2 = Configuration
set PLATFORM=%1
set CONFIG=%2

REM Build the path to the include target folder
REM %~dp0 expands to the directory of the batch file (scripts\)
set INC_TARGET=%~dp0..\..\%PLATFORM%\%CONFIG%\include

REM Remove 'include' directory if it exists
if exist "%INC_TARGET%" (
    echo Deleting: %INC_TARGET%
    rmdir /s /q "%INC_TARGET%"
)

mkdir "%INC_TARGET%"
echo Creating: %INC_TARGET%

REM Build the path to the lib target folder
set LIB_TARGET=%~dp0..\..\%PLATFORM%\%CONFIG%\lib

REM Remove 'lib' directory if it exists
if exist "%LIB_TARGET%" (
    echo Deleting: %LIB_TARGET%
    rmdir /s /q "%LIB_TARGET%"
)

mkdir "%LIB_TARGET%"
echo Creating: %LIB_TARGET%

ENDLOCAL