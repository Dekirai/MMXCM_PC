cmake_minimum_required(VERSION 3.24)
project(MMXCM_PC VERSION 0.6.0 LANGUAGES C CXX RC)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
  message(FATAL_ERROR "MMXCM_PC must be built for 32-bit x86 (the original data formats store 32-bit pointers). "
                      "Use the x86 compiler environment (vcvarsamd64_x86.bat), see scripts/build.cmd.")
endif()

# No path of the build machine in the binaries: __FILE__ (SDL's asserts, log lines) keeps only the
# part below the build or the source folder (work/deps included), for every target from here on, the
# fetched libraries too; MSVC /d1trimfile, the first matching prefix applies (the longer one first).
# The executable names its PDB without a folder (/PDBALTPATH below), and scripts/package.cmd builds
# from a substituted drive so that the PDB holds no profile path either.
if(MSVC)
  foreach(prefix "${CMAKE_BINARY_DIR}" "${CMAKE_SOURCE_DIR}")
    add_compile_options("$<$<COMPILE_LANGUAGE:C,CXX>:/d1trimfile:${prefix}/>")
  endforeach()
endif()

# Third-party sources: a local copy in work/deps (offline builds) or pinned downloads.
set(MMXCM_DEPS_DIR "${CMAKE_SOURCE_DIR}/work/deps" CACHE PATH
    "Directory with sdl3/, imgui/, zstd/, zlib/, bzip2/ and lzmasdk/ sources")
set(SDL_SHARED OFF CACHE BOOL "" FORCE)
set(SDL_STATIC ON CACHE BOOL "" FORCE)
set(SDL_TEST_LIBRARY OFF CACHE BOOL "" FORCE)
set(SDL_TESTS OFF CACHE BOOL "" FORCE)
set(SDL_EXAMPLES OFF CACHE BOOL "" FORCE)
include(FetchContent)
if(EXISTS "${MMXCM_DEPS_DIR}/sdl3/CMakeLists.txt")
  set(FETCHCONTENT_SOURCE_DIR_SDL3 "${MMXCM_DEPS_DIR}/sdl3")
endif()
if(EXISTS "${MMXCM_DEPS_DIR}/imgui/imgui.cpp")
  set(FETCHCONTENT_SOURCE_DIR_IMGUI_SRC "${MMXCM_DEPS_DIR}/imgui")
endif()
# libusb (LGPL 2.1, a separate DLL that SDL loads at runtime): SDL sees the Switch 2 Pro controller
# and the GameCube controller adapters (Nintendo WUP-028, Mayflash in "Wii U" mode) only through it.
# work/deps/libusb holds include/libusb.h, lib/libusb-1.0.lib and bin/libusb-1.0.dll (Win32, static
# C runtime; scripts/build_libusb.cmd builds it). Without that folder SDL is built without libusb
# and the game runs the same, only without those controllers.
set(MMXCM_LIBUSB_DIR "${MMXCM_DEPS_DIR}/libusb")
set(MMXCM_LIBUSB_DLL "")
if(EXISTS "${MMXCM_LIBUSB_DIR}/include/libusb.h" AND EXISTS "${MMXCM_LIBUSB_DIR}/lib/libusb-1.0.lib" AND
   EXISTS "${MMXCM_LIBUSB_DIR}/bin/libusb-1.0.dll")
  set(LibUSB_INCLUDE_PATH "${MMXCM_LIBUSB_DIR}/include" CACHE PATH "libusb.h folder" FORCE)
  set(LibUSB_LIBRARY "${MMXCM_LIBUSB_DIR}/lib/libusb-1.0.lib" CACHE FILEPATH "libusb import library" FORCE)
  set(MMXCM_LIBUSB_DLL "${MMXCM_LIBUSB_DIR}/bin/libusb-1.0.dll")
  # (SDL_HIDAPI_LIBUSB_SHARED, on by default: SDL loads the DLL by name instead of linking it)
  message(STATUS "libusb: ${MMXCM_LIBUSB_DIR}")
else()
  message(STATUS "libusb: ${MMXCM_LIBUSB_DIR} not found, SDL is built without it "
                 "(no Switch 2 Pro controller, no GameCube controller adapter; see scripts/build_libusb.cmd)")
endif()
FetchContent_Declare(SDL3
  URL https://codeload.github.com/libsdl-org/SDL/zip/fa2c02bb6e21974a89ea9824bc53c9932abe5f9c
  URL_HASH SHA256=ab7a774d41332dc73e6cad6ed9cb14b91cb1de76497dca116be7080f069a703a
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_Declare(imgui_src
  URL https://codeload.github.com/ocornut/imgui/zip/f1cc2ae15e53a861a874c3034aae6798fde194ab
  URL_HASH SHA256=008e1f3398e1c6e4d317ae4a05d2dec597bd360f4f3717b1d96e9edb66dba34f
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE)

# Decoders for compressed disc images (RVZ/WIA: Zstandard, bzip2, LZMA, LZMA2; GCZ: zlib). Only
# their decoder sources are compiled (and zlib's compressor, for texture dumps). SOURCE_SUBDIR names
# a folder that does not exist, so FetchContent just unpacks them and never adds their own CMake
# projects.
if(EXISTS "${MMXCM_DEPS_DIR}/zstd/lib/zstd.h")
  set(FETCHCONTENT_SOURCE_DIR_ZSTD "${MMXCM_DEPS_DIR}/zstd")
endif()
if(EXISTS "${MMXCM_DEPS_DIR}/zlib/zlib.h")
  set(FETCHCONTENT_SOURCE_DIR_ZLIB "${MMXCM_DEPS_DIR}/zlib")
endif()
if(EXISTS "${MMXCM_DEPS_DIR}/bzip2/bzlib.h")
  set(FETCHCONTENT_SOURCE_DIR_BZIP2 "${MMXCM_DEPS_DIR}/bzip2")
endif()
if(EXISTS "${MMXCM_DEPS_DIR}/lzmasdk/C/LzmaDec.c")
  set(FETCHCONTENT_SOURCE_DIR_LZMASDK "${MMXCM_DEPS_DIR}/lzmasdk")
endif()
FetchContent_Declare(zstd  # Zstandard 1.5.7 (BSD license)
  URL https://codeload.github.com/meta/zstd/zip/f8745da6ff1ad1e7bab384bd1f9d742439278e99
  URL_HASH SHA256=e3b677f3edf60df600b1cc56f629e8cac93d5f2bd421d8f71c33d88abd3bff46
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE SOURCE_SUBDIR _no_cmake)
FetchContent_Declare(zlib  # zlib 1.3.2 (zlib license)
  URL https://codeload.github.com/madler/zlib/zip/da607da739fa6047df13e66a2af6b8bec7c2a498
  URL_HASH SHA256=21de001766abb1f5bfdfb3c23aa42d30a6bbd7eddd37131d5e7fe89c5ec068f8
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE SOURCE_SUBDIR _no_cmake)
FetchContent_Declare(bzip2  # bzip2 1.0.8 (BSD-style license)
  URL https://codeload.github.com/libarchive/bzip2/zip/6a8690fc8d26c815e798c588f796eabe9d684cf0
  URL_HASH SHA256=db4a28354eeea2c892b50f1610cad79c52ed5122fdbac84cbbf697f5ac7da806
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE SOURCE_SUBDIR _no_cmake)
FetchContent_Declare(lzmasdk  # 7-Zip 25.01: only the public domain LZMA/LZMA2 decoder is compiled
  URL https://codeload.github.com/ip7z/7zip/zip/5e96a8279489832924056b1fa82f29d5837c9469
  URL_HASH SHA256=c109f5b3dc6e311660d017e85436fa11f55a33c6e29874315139fd5190c95e9a
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE SOURCE_SUBDIR _no_cmake)
FetchContent_MakeAvailable(SDL3 imgui_src zstd zlib bzip2 lzmasdk)
find_package(OpenGL REQUIRED)

set(MMXCM_ZSTD_DIR ${zstd_SOURCE_DIR}/lib)
add_library(mmxcm_zstd STATIC
  ${MMXCM_ZSTD_DIR}/common/debug.c ${MMXCM_ZSTD_DIR}/common/entropy_common.c ${MMXCM_ZSTD_DIR}/common/error_private.c
  ${MMXCM_ZSTD_DIR}/common/fse_decompress.c ${MMXCM_ZSTD_DIR}/common/pool.c ${MMXCM_ZSTD_DIR}/common/threading.c
  ${MMXCM_ZSTD_DIR}/common/xxhash.c ${MMXCM_ZSTD_DIR}/common/zstd_common.c
  ${MMXCM_ZSTD_DIR}/decompress/huf_decompress.c ${MMXCM_ZSTD_DIR}/decompress/zstd_ddict.c
  ${MMXCM_ZSTD_DIR}/decompress/zstd_decompress.c ${MMXCM_ZSTD_DIR}/decompress/zstd_decompress_block.c)
target_include_directories(mmxcm_zstd PUBLIC ${MMXCM_ZSTD_DIR})
target_compile_definitions(mmxcm_zstd PRIVATE ZSTD_DISABLE_ASM ZSTD_LEGACY_SUPPORT=0)
add_library(mmxcm_zlib STATIC
  ${zlib_SOURCE_DIR}/adler32.c ${zlib_SOURCE_DIR}/crc32.c ${zlib_SOURCE_DIR}/inffast.c ${zlib_SOURCE_DIR}/inflate.c
  ${zlib_SOURCE_DIR}/inftrees.c ${zlib_SOURCE_DIR}/zutil.c ${zlib_SOURCE_DIR}/uncompr.c
  # (the compressor too: PNG texture dumps, texture_pack.cpp)
  ${zlib_SOURCE_DIR}/compress.c ${zlib_SOURCE_DIR}/deflate.c ${zlib_SOURCE_DIR}/trees.c)
target_include_directories(mmxcm_zlib PUBLIC ${zlib_SOURCE_DIR})
target_compile_definitions(mmxcm_zlib PRIVATE _CRT_SECURE_NO_WARNINGS _CRT_NONSTDC_NO_DEPRECATE)
# bzlib.c also refers to the compressor, so every library source is needed.
add_library(mmxcm_bzip2 STATIC
  ${bzip2_SOURCE_DIR}/blocksort.c ${bzip2_SOURCE_DIR}/huffman.c ${bzip2_SOURCE_DIR}/crctable.c
  ${bzip2_SOURCE_DIR}/randtable.c ${bzip2_SOURCE_DIR}/compress.c ${bzip2_SOURCE_DIR}/decompress.c
  ${bzip2_SOURCE_DIR}/bzlib.c)
target_include_directories(mmxcm_bzip2 PUBLIC ${bzip2_SOURCE_DIR})
target_compile_definitions(mmxcm_bzip2 PRIVATE _CRT_SECURE_NO_WARNINGS)
add_library(mmxcm_lzma STATIC ${lzmasdk_SOURCE_DIR}/C/LzmaDec.c ${lzmasdk_SOURCE_DIR}/C/Lzma2Dec.c)
target_include_directories(mmxcm_lzma PUBLIC ${lzmasdk_SOURCE_DIR}/C)
# Decoders of music packs (music_pack.cpp): miniaudio 0.11.23 (public domain or MIT No Attribution;
# its built-in dr_wav, dr_flac and dr_mp3) and stb_vorbis 1.22 (public domain or MIT), vendored in
# third_party/. Only their decoders are compiled (src/platform/audio_decoders.h).
add_library(mmxcm_audiodec STATIC ${CMAKE_SOURCE_DIR}/src/platform/audio_decoders.c)
target_include_directories(mmxcm_audiodec PUBLIC ${CMAKE_SOURCE_DIR}/third_party/miniaudio
                           PRIVATE ${CMAKE_SOURCE_DIR}/third_party/stb_vorbis ${CMAKE_SOURCE_DIR}/src)
if(MSVC)
  foreach(lib mmxcm_zstd mmxcm_zlib mmxcm_bzip2 mmxcm_lzma mmxcm_audiodec)
    target_compile_options(${lib} PRIVATE /w)
  endforeach()
endif()

# Dear ImGui with its SDL3 and OpenGL 3 backends: the in-game settings menu and on-screen display.
add_library(mmxcm_imgui STATIC
  ${imgui_src_SOURCE_DIR}/imgui.cpp ${imgui_src_SOURCE_DIR}/imgui_draw.cpp ${imgui_src_SOURCE_DIR}/imgui_tables.cpp
  ${imgui_src_SOURCE_DIR}/imgui_widgets.cpp ${imgui_src_SOURCE_DIR}/backends/imgui_impl_sdl3.cpp
  ${imgui_src_SOURCE_DIR}/backends/imgui_impl_opengl3.cpp)
target_include_directories(mmxcm_imgui PUBLIC ${imgui_src_SOURCE_DIR} ${imgui_src_SOURCE_DIR}/backends)
target_compile_definitions(mmxcm_imgui PUBLIC IMGUI_DISABLE_OBSOLETE_FUNCTIONS)
target_link_libraries(mmxcm_imgui PUBLIC SDL3::SDL3-static)
if(MSVC)
  target_compile_options(mmxcm_imgui PRIVATE /utf-8)
endif()

file(GLOB MMXCM_GAME_SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/game/*.cpp ${CMAKE_SOURCE_DIR}/src/game/battle/*.cpp
     ${CMAKE_SOURCE_DIR}/src/game/efc/*.cpp ${CMAKE_SOURCE_DIR}/src/game/menu/*.cpp ${CMAKE_SOURCE_DIR}/src/game/snd/*.cpp)
file(GLOB MMXCM_PLATFORM_SOURCES CONFIGURE_DEPENDS
  ${CMAKE_SOURCE_DIR}/src/common/*.cpp
  ${CMAKE_SOURCE_DIR}/src/platform/*.cpp
  ${CMAKE_SOURCE_DIR}/src/platform/gx/*.cpp
  ${CMAKE_SOURCE_DIR}/src/platform/sdk/*.cpp
  ${CMAKE_SOURCE_DIR}/src/platform/sound/*.cpp)

# res/mmxcm.rc: the icon
add_executable(mmxcm WIN32 ${MMXCM_GAME_SOURCES} ${MMXCM_PLATFORM_SOURCES} ${CMAKE_SOURCE_DIR}/res/mmxcm.rc)
set_source_files_properties(${CMAKE_SOURCE_DIR}/res/mmxcm.rc PROPERTIES OBJECT_DEPENDS ${CMAKE_SOURCE_DIR}/res/mmxcm.ico)
target_include_directories(mmxcm PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_compile_definitions(mmxcm PRIVATE MMXCM_VERSION="${PROJECT_VERSION}" _CRT_SECURE_NO_WARNINGS NOMINMAX)
option(MMXCM_WIDTH_CHECK "Report mixed-size accesses to native game memory (debug aid)" OFF)
if(MMXCM_WIDTH_CHECK)
  target_compile_definitions(mmxcm PRIVATE MMXCM_WIDTH_CHECK)
endif()
target_link_libraries(mmxcm PRIVATE SDL3::SDL3-static OpenGL::GL mmxcm_imgui mmxcm_zstd mmxcm_zlib mmxcm_bzip2 mmxcm_lzma
                      mmxcm_audiodec)
if(MSVC)
  target_compile_options(mmxcm PRIVATE /W3 /permissive- /utf-8 /bigobj /wd4244 /wd4267 /wd4305 /Zi /Oy-)
  target_link_options(mmxcm PRIVATE /LARGEADDRESSAWARE /SUBSYSTEM:CONSOLE /DEBUG /OPT:REF /OPT:ICF
                      /PDBALTPATH:%_PDB%)
endif()
set_target_properties(mmxcm PROPERTIES OUTPUT_NAME "MMXCM_PC")
# MMXCM_PC_LIBUSB: the game logs whether SDL was built with libusb
if(MMXCM_LIBUSB_DLL)
  target_compile_definitions(mmxcm PRIVATE MMXCM_PC_LIBUSB)
  # (checked on every build, also when only the DLL changed)
  add_custom_target(mmxcm_libusb ALL
    COMMAND ${CMAKE_COMMAND} -E copy_if_different "${MMXCM_LIBUSB_DLL}" "$<TARGET_FILE_DIR:mmxcm>"
    COMMENT "libusb-1.0.dll next to MMXCM_PC.exe")
endif()

install(TARGETS mmxcm RUNTIME DESTINATION .)
install(FILES README.md LICENSE THIRD_PARTY_NOTICES.md DESTINATION . OPTIONAL)
install(FILES docs/MANUAL.md docs/DEVELOPING.md docs/ARCHITECTURE.md DESTINATION docs)
if(MMXCM_LIBUSB_DLL)
  install(FILES "${MMXCM_LIBUSB_DLL}" DESTINATION .)
endif()
