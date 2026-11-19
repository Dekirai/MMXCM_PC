@echo off
rem Builds the Release configuration and packs it for players:
rem dist\MMXCM_PC-<version>-<commit>-win32.zip with MMXCM_PC.exe, its PDB (the
rem crash handler names functions with it), a commented settings.ini,
rem README.txt and THIRD_PARTY_NOTICES.txt. No game data is packed.
rem Usage: scripts\package.cmd
setlocal
cd /d %~dp0\..
call scripts\build.cmd Release
if errorlevel 1 exit /b 1
for /f "tokens=4 delims=( " %%v in ('findstr /b /c:"project(MMXCM_PC VERSION" CMakeLists.txt') do set VERSION=%%v
for /f %%h in ('git rev-parse --short HEAD') do set COMMIT=%%h
set NAME=MMXCM_PC-%VERSION%-%COMMIT%-win32
set OUT=dist\%NAME%
if exist "%OUT%" rmdir /s /q "%OUT%"
if exist "dist\%NAME%.zip" del "dist\%NAME%.zip"
mkdir "%OUT%"
copy /y build\x86-Release\MMXCM_PC.exe "%OUT%\" >nul || exit /b 1
copy /y build\x86-Release\MMXCM_PC.pdb "%OUT%\" >nul
copy /y scripts\package\settings.ini "%OUT%\" >nul || exit /b 1
copy /y scripts\package\README.txt "%OUT%\" >nul || exit /b 1

rem third-party licenses (the libraries are linked into the executable)
set "SDL_LIC=work\deps\sdl3\LICENSE.txt"
if not exist "%SDL_LIC%" set "SDL_LIC=build\x86-Release\_deps\sdl3-src\LICENSE.txt"
set "IMGUI_LIC=work\deps\imgui\LICENSE.txt"
if not exist "%IMGUI_LIC%" set "IMGUI_LIC=build\x86-Release\_deps\imgui-src\LICENSE.txt"
set "ZSTD_LIC=work\deps\zstd\LICENSE"
if not exist "%ZSTD_LIC%" set "ZSTD_LIC=build\x86-Release\_deps\zstd-src\LICENSE"
set "ZLIB_LIC=work\deps\zlib\LICENSE"
if not exist "%ZLIB_LIC%" set "ZLIB_LIC=build\x86-Release\_deps\zlib-src\LICENSE"
set "BZIP2_LIC=work\deps\bzip2\LICENSE"
if not exist "%BZIP2_LIC%" set "BZIP2_LIC=build\x86-Release\_deps\bzip2-src\LICENSE"
set "N=%OUT%\THIRD_PARTY_NOTICES.txt"
> "%N%" echo MMXCM_PC includes the following third-party software.
>> "%N%" echo.
>> "%N%" echo === SDL 3 (zlib license) ===
if exist "%SDL_LIC%" (type "%SDL_LIC%" >> "%N%") else (echo SDL license file not found & exit /b 1)
>> "%N%" echo.
>> "%N%" echo === Dear ImGui (MIT license) ===
if exist "%IMGUI_LIC%" (type "%IMGUI_LIC%" >> "%N%") else (echo Dear ImGui license file not found & exit /b 1)
>> "%N%" echo.
>> "%N%" echo === Zstandard (BSD license; reads RVZ disc images) ===
if exist "%ZSTD_LIC%" (type "%ZSTD_LIC%" >> "%N%") else (echo Zstandard license file not found & exit /b 1)
>> "%N%" echo.
>> "%N%" echo === zlib (zlib license; reads GCZ disc images) ===
if exist "%ZLIB_LIC%" (type "%ZLIB_LIC%" >> "%N%") else (echo zlib license file not found & exit /b 1)
>> "%N%" echo.
>> "%N%" echo === bzip2 / libbzip2 (BSD-style license; reads WIA and RVZ disc images) ===
if exist "%BZIP2_LIC%" (type "%BZIP2_LIC%" >> "%N%") else (echo bzip2 license file not found & exit /b 1)
>> "%N%" echo.
>> "%N%" echo === LZMA SDK decoder (public domain; reads WIA and RVZ disc images) ===
>> "%N%" echo LzmaDec.c and Lzma2Dec.c of the LZMA SDK (7-Zip 25.01) by Igor Pavlov, placed in the public domain.
>> "%N%" echo.
>> "%N%" echo === fdlibm (the game's math library, reconstructed) ===
>> "%N%" echo Copyright (C) 1993 by Sun Microsystems, Inc. All rights reserved.
>> "%N%" echo Developed at SunPro, a Sun Microsystems, Inc. business. Permission to use,
>> "%N%" echo copy, modify, and distribute this software is freely granted, provided
>> "%N%" echo that this notice is preserved.

powershell -NoProfile -Command "Compress-Archive -Force -Path '%OUT%\*' -DestinationPath 'dist\%NAME%.zip'"
if errorlevel 1 exit /b 1
echo dist\%NAME%.zip
