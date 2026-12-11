@echo off
rem Builds libusb 1.0.30 (LGPL 2.1) for SDL into work\deps\libusb: include\libusb.h,
rem lib\libusb-1.0.lib (import library), bin\libusb-1.0.dll (Win32, static C runtime),
rem COPYING, AUTHORS and the source archive. SDL loads the DLL at runtime for the Switch 2 Pro
rem controller and the GameCube controller adapters; CMake picks the folder up when it exists
rem (re-run CMake afterwards: delete build\x86-Release\CMakeCache.txt). Without it the game
rem builds and runs as well, only without those controllers.
rem Usage: scripts\build_libusb.cmd
setlocal
cd /d %~dp0\..
set VERSION=1.0.30
set SHA256=fea36f34f9156400209595e300840767ab1a385ede1dc7ee893015aea9c6dbaf
set "URL=https://github.com/libusb/libusb/releases/download/v%VERSION%/libusb-%VERSION%.tar.bz2"
set "TMPDIR=build\libusb-src"
set "OUT=work\deps\libusb"
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
set VSROOT=
if exist "%VSWHERE%" (
  for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -prerelease -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSROOT=%%i"
)
if "%VSROOT%"=="" (
  echo Visual Studio with C++ tools was not found.
  exit /b 1
)
if exist "%TMPDIR%" rmdir /s /q "%TMPDIR%"
mkdir "%TMPDIR%"
curl.exe -sSL -o "%TMPDIR%\libusb.tar.bz2" "%URL%" || exit /b 1
powershell -NoProfile -Command "if ((Get-FileHash '%TMPDIR%\libusb.tar.bz2' -Algorithm SHA256).Hash -ne '%SHA256%') { Write-Host 'libusb archive: wrong SHA256'; exit 1 }"
if errorlevel 1 exit /b 1
tar -xjf "%TMPDIR%\libusb.tar.bz2" -C "%TMPDIR%" || exit /b 1
set "SRC=%TMPDIR%\libusb-%VERSION%"
rem (the DLL names its PDB without a folder: no path of this machine in the binary)
set "LINK=/PDBALTPATH:%%_PDB%%"
"%VSROOT%\MSBuild\Current\Bin\MSBuild.exe" "%SRC%\msvc\libusb_dll.vcxproj" /nologo /v:minimal /m /p:Configuration=Release-MT /p:Platform=Win32
if errorlevel 1 exit /b 1
for /r "%SRC%\build" %%f in (libusb-1.0.dll) do if exist "%%f" set "DLLDIR=%%~dpf"
if "%DLLDIR%"=="" (
  echo libusb-1.0.dll was not built.
  exit /b 1
)
if exist "%OUT%" rmdir /s /q "%OUT%"
mkdir "%OUT%\include" "%OUT%\lib" "%OUT%\bin"
copy /y "%SRC%\libusb\libusb.h" "%OUT%\include\" >nul || exit /b 1
copy /y "%DLLDIR%libusb-1.0.lib" "%OUT%\lib\" >nul || exit /b 1
copy /y "%DLLDIR%libusb-1.0.dll" "%OUT%\bin\" >nul || exit /b 1
copy /y "%SRC%\COPYING" "%OUT%\" >nul
copy /y "%SRC%\AUTHORS" "%OUT%\" >nul
copy /y "%TMPDIR%\libusb.tar.bz2" "%OUT%\libusb-%VERSION%.tar.bz2" >nul
> "%OUT%\VERSION.txt" echo libusb %VERSION% (LGPL 2.1), built by scripts\build_libusb.cmd from
>> "%OUT%\VERSION.txt" echo %URL%
>> "%OUT%\VERSION.txt" echo (SHA-256 %SHA256%, kept here as libusb-%VERSION%.tar.bz2)
>> "%OUT%\VERSION.txt" echo with libusb's own msvc\libusb_dll.vcxproj, configuration Release-MT, platform Win32
>> "%OUT%\VERSION.txt" echo (static C runtime: the DLL needs only KERNEL32).
rmdir /s /q "%TMPDIR%"
echo libusb %VERSION% is in %OUT%
