@echo off
rem Builds the Release configuration and packs it for players:
rem dist\MMXCM_PC-<version>-<commit>-win32.zip with MMXCM_PC.exe, its PDB (the
rem crash handler names functions with it), libusb-1.0.dll with its source
rem archive (when work\deps\libusb exists), a commented settings.ini,
rem README.txt, LICENSE.txt and THIRD_PARTY_NOTICES.txt. No game data is packed.
rem The build runs in build\x86-Package from a substituted drive letter (subst, removed again
rem at the end) with TMP below it: the executable and its PDB then hold no path of this machine
rem (no user profile folder). The zip is written with forward slashes (Windows tar).
rem Usage: scripts\package.cmd
setlocal
cd /d %~dp0\..
set PKGDRIVE=
for %%d in (P Q R S T U V W Y Z) do if not defined PKGDRIVE if not exist %%d:\ set PKGDRIVE=%%d
if not defined PKGDRIVE (
  echo no free drive letter for the package build
  exit /b 1
)
subst %PKGDRIVE%: "%CD%"
if errorlevel 1 exit /b 1
call :package
set RESULT=%errorlevel%
cd /d %~dp0\..
subst %PKGDRIVE%: /d
exit /b %RESULT%

:package
cd /d %PKGDRIVE%:\
if not exist build\tmp mkdir build\tmp
set "TMP=%PKGDRIVE%:\build\tmp"
set "TEMP=%PKGDRIVE%:\build\tmp"
set "BUILD=build\x86-Package"
call scripts\build.cmd Release %BUILD%
if errorlevel 1 exit /b 1
cd /d %PKGDRIVE%:\
for /f "tokens=4 delims=( " %%v in ('findstr /b /c:"project(MMXCM_PC VERSION" CMakeLists.txt') do set VERSION=%%v
for /f %%h in ('git rev-parse --short HEAD') do set COMMIT=%%h
set NAME=MMXCM_PC-%VERSION%-%COMMIT%-win32
set OUT=dist\%NAME%
if exist "%OUT%" rmdir /s /q "%OUT%"
if exist "dist\%NAME%.zip" del "dist\%NAME%.zip"
mkdir "%OUT%"
copy /y %BUILD%\MMXCM_PC.exe "%OUT%\" >nul || exit /b 1
copy /y %BUILD%\MMXCM_PC.pdb "%OUT%\" >nul
copy /y scripts\package\settings.ini "%OUT%\" >nul || exit /b 1
copy /y scripts\package\README.txt "%OUT%\" >nul || exit /b 1
copy /y LICENSE "%OUT%\LICENSE.txt" >nul || exit /b 1
rem libusb (LGPL 2.1): a separate DLL that SDL loads at runtime (Switch 2 Pro controller, GameCube
rem controller adapters); its source archive goes along for the LGPL (scripts\build_libusb.cmd)
set "LIBUSB=work\deps\libusb"
set HAVE_LIBUSB=0
if exist "%BUILD%\libusb-1.0.dll" if exist "%LIBUSB%\COPYING" set HAVE_LIBUSB=1
if "%HAVE_LIBUSB%"=="1" (
  copy /y %BUILD%\libusb-1.0.dll "%OUT%\" >nul || exit /b 1
  mkdir "%OUT%\third_party_source"
  copy /y "%LIBUSB%\libusb-1.0.30.tar.bz2" "%OUT%\third_party_source\" >nul || exit /b 1
) else (
  echo warning: no libusb-1.0.dll: the package has no Switch 2 Pro controller and GameCube adapter support
)

rem third-party licenses (the libraries are linked into the executable)
set "SDL_LIC=work\deps\sdl3\LICENSE.txt"
if not exist "%SDL_LIC%" set "SDL_LIC=%BUILD%\_deps\sdl3-src\LICENSE.txt"
set "IMGUI_LIC=work\deps\imgui\LICENSE.txt"
if not exist "%IMGUI_LIC%" set "IMGUI_LIC=%BUILD%\_deps\imgui-src\LICENSE.txt"
set "ZSTD_LIC=work\deps\zstd\LICENSE"
if not exist "%ZSTD_LIC%" set "ZSTD_LIC=%BUILD%\_deps\zstd-src\LICENSE"
set "ZLIB_LIC=work\deps\zlib\LICENSE"
if not exist "%ZLIB_LIC%" set "ZLIB_LIC=%BUILD%\_deps\zlib-src\LICENSE"
set "BZIP2_LIC=work\deps\bzip2\LICENSE"
if not exist "%BZIP2_LIC%" set "BZIP2_LIC=%BUILD%\_deps\bzip2-src\LICENSE"
set "N=%OUT%\THIRD_PARTY_NOTICES.txt"
> "%N%" echo MMXCM_PC includes the following third-party software.
>> "%N%" echo.
>> "%N%" echo === SDL 3 (zlib license) ===
if exist "%SDL_LIC%" (type "%SDL_LIC%" >> "%N%") else (echo SDL license file not found & exit /b 1)
>> "%N%" echo.
>> "%N%" echo === HIDAPI (BSD-style license; part of SDL 3, game controllers) ===
set "HIDAPI_LIC=work\deps\sdl3\src\hidapi\LICENSE-bsd.txt"
if not exist "%HIDAPI_LIC%" set "HIDAPI_LIC=%BUILD%\_deps\sdl3-src\src\hidapi\LICENSE-bsd.txt"
if exist "%HIDAPI_LIC%" (type "%HIDAPI_LIC%" >> "%N%") else (echo HIDAPI license file not found & exit /b 1)
>> "%N%" echo.
>> "%N%" echo === Dear ImGui (MIT license) ===
if exist "%IMGUI_LIC%" (type "%IMGUI_LIC%" >> "%N%") else (echo Dear ImGui license file not found & exit /b 1)
>> "%N%" echo.
>> "%N%" echo === Zstandard (BSD license; reads RVZ disc images; its xxHash names texture pack files) ===
if exist "%ZSTD_LIC%" (type "%ZSTD_LIC%" >> "%N%") else (echo Zstandard license file not found & exit /b 1)
>> "%N%" echo.
>> "%N%" echo === zlib (zlib license; reads GCZ disc images, texture pack PNGs and writes texture dumps) ===
if exist "%ZLIB_LIC%" (type "%ZLIB_LIC%" >> "%N%") else (echo zlib license file not found & exit /b 1)
>> "%N%" echo.
>> "%N%" echo === bzip2 / libbzip2 (BSD-style license; reads WIA and RVZ disc images) ===
if exist "%BZIP2_LIC%" (type "%BZIP2_LIC%" >> "%N%") else (echo bzip2 license file not found & exit /b 1)
>> "%N%" echo.
if "%HAVE_LIBUSB%"=="1" (
  >> "%N%" echo === libusb 1.0.30 ^(GNU LGPL 2.1; libusb-1.0.dll, used by SDL for USB controllers^) ===
  >> "%N%" echo libusb-1.0.dll is libusb 1.0.30, built unmodified from the official source release
  >> "%N%" echo https://github.com/libusb/libusb/releases/tag/v1.0.30 with its own Visual Studio project
  >> "%N%" echo ^(msvc\libusb_dll.vcxproj, configuration Release-MT, Win32^). That source archive is included as
  >> "%N%" echo third_party_source\libusb-1.0.30.tar.bz2. MMXCM_PC loads the DLL at runtime through SDL; it can
  >> "%N%" echo be replaced with another build of libusb 1.0.x for Win32 ^(x86^) under the same name.
  >> "%N%" echo.
  type "%LIBUSB%\COPYING" >> "%N%"
  >> "%N%" echo.
)
>> "%N%" echo === LZMA SDK decoder (public domain; reads WIA and RVZ disc images) ===
>> "%N%" echo LzmaDec.c and Lzma2Dec.c of the LZMA SDK (7-Zip 25.01) by Igor Pavlov, placed in the public domain.
>> "%N%" echo.
>> "%N%" echo === fdlibm (the game's math library, reconstructed) ===
>> "%N%" echo Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
>> "%N%" echo Developed at SunPro, a Sun Microsystems, Inc. business. Permission to use,
>> "%N%" echo copy, modify, and distribute this software is freely granted, provided
>> "%N%" echo that this notice is preserved.
>> "%N%" echo.
>> "%N%" echo === miniaudio 0.11.23 (public domain or MIT No Attribution; decodes replacement music) ===
if exist "third_party\miniaudio\LICENSE" (type "third_party\miniaudio\LICENSE" >> "%N%") else (echo miniaudio license file not found & exit /b 1)
>> "%N%" echo.
>> "%N%" echo === stb_vorbis 1.22 (public domain or MIT; decodes Ogg Vorbis replacement music) ===
>> "%N%" echo stb_vorbis.c by Sean Barrett, http://nothings.org/stb_vorbis/ - available under 2 licenses,
>> "%N%" echo choose whichever you prefer: MIT License, Copyright (c) 2017 Sean Barrett, or public domain
>> "%N%" echo (www.unlicense.org). Both license texts are at the end of third_party\stb_vorbis\stb_vorbis.c.
>> "%N%" echo MIT License: Permission is hereby granted, free of charge, to any person obtaining a copy of this
>> "%N%" echo software and associated documentation files (the "Software"), to deal in the Software without
>> "%N%" echo restriction, including without limitation the rights to use, copy, modify, merge, publish,
>> "%N%" echo distribute, sublicense, and/or sell copies of the Software, and to permit persons to whom the
>> "%N%" echo Software is furnished to do so, subject to the following conditions: The above copyright notice
>> "%N%" echo and this permission notice shall be included in all copies or substantial portions of the
>> "%N%" echo Software. THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED,
>> "%N%" echo INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE
>> "%N%" echo AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM,
>> "%N%" echo DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT
>> "%N%" echo OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.

set FILES=MMXCM_PC.exe MMXCM_PC.pdb settings.ini README.txt LICENSE.txt THIRD_PARTY_NOTICES.txt
if "%HAVE_LIBUSB%"=="1" set FILES=%FILES% libusb-1.0.dll third_party_source
"%SystemRoot%\System32\tar.exe" -a -c -f "dist\%NAME%.zip" -C "%OUT%" %FILES%
if errorlevel 1 exit /b 1
echo dist\%NAME%.zip
exit /b 0
