@echo off
rem Builds MMXCM_PC (32-bit x86) into build\x86-<Config>.
rem Usage: scripts\build.cmd [Release|Debug|RelWithDebInfo] [build folder]
setlocal
set CONFIG=%1
if "%CONFIG%"=="" set CONFIG=Release
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
set VSROOT=
if exist "%VSWHERE%" (
  for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -prerelease -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSROOT=%%i"
)
if "%VSROOT%"=="" (
  echo Visual Studio with C++ tools was not found.
  exit /b 1
)
call "%VSROOT%\VC\Auxiliary\Build\vcvarsamd64_x86.bat" >nul
if errorlevel 1 exit /b 1
set "CMAKE=%VSROOT%\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"
if not exist "%CMAKE%" set CMAKE=cmake
cd /d %~dp0\..
set BUILDDIR=build\x86-%CONFIG%
if not "%~2"=="" set "BUILDDIR=%~2"
if not exist %BUILDDIR%\CMakeCache.txt (
  "%CMAKE%" -S . -B %BUILDDIR% -G Ninja -DCMAKE_BUILD_TYPE=%CONFIG%
  if errorlevel 1 exit /b 1
)
"%CMAKE%" --build %BUILDDIR% --parallel 8 -- -k 0
