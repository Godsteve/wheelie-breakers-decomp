@echo off
rem Builds the game from this project and checks it against the original program.
rem Usage: build.bat [folder with the compilers]     (default: build\compilers)
cd /d "%~dp0"
set COMPILERS=%~1
if "%COMPILERS%"=="" set COMPILERS=build/compilers
python configure.py --compilers "%COMPILERS%" || exit /b 1
ninja
