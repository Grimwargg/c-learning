@echo OFF

SETLOCAL

REM %1 = Platform %2 = Configuration
set PLATFORM=%1
set CONFIG=%2

REM Build the path to the target folder
REM %~dp0 expands to the directory of the batch file (scripts\)
set TARGET=%~dp0..\..\%PLATFORM%\%CONFIG%\include
set LIB_TARGET=%~dp0..\..\%PLATFORM%\%CONFIG%\lib

REM Copy tdZipper.hpp to the build-specific include directory
copy /Y "%~dp0..\include\tdZipper.hpp" "%TARGET%"
echo Copying: "tdZipper.hpp" to %TARGET%

REM Copy TD_File.h to the build-specific include directory
copy /Y "%~dp0..\..\..\..\file\TD_File.h" "%TARGET%"
echo Copying: "TD_File.h" to %TARGET% 

REM Check if configuration is Debug (case-insensitive)
if /I "%CONFIG%"=="Debug" (
    echo Deleting .idb file for Debug build...
    del /q "%~dp0..\..\%PLATFORM%\%CONFIG%\lib\tdzip64d.idb"
)

REM Copy zlibstat.lib to the build-specific include directory
copy /Y "%~dp0..\..\..\..\zlib\zlibstat.lib" "%LIB_TARGET%"
echo Copying: "zlibstat.lib" to %LIB_TARGET% 

ENDLOCAL