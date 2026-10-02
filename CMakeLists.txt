cmake_minimum_required(VERSION 3.24)
project(MMXCM_PC VERSION 0.1.0 LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")

if(NOT CMAKE_SIZEOF_VOID_P EQUAL 4)
  message(FATAL_ERROR "MMXCM_PC must be built for 32-bit x86 (the original data formats store 32-bit pointers). "
                      "Use the x86 compiler environment (vcvarsamd64_x86.bat), see scripts/build.cmd.")
endif()

# Third-party sources: a local copy in work/deps (offline builds) or pinned downloads.
set(MMXCM_DEPS_DIR "${CMAKE_SOURCE_DIR}/work/deps" CACHE PATH "Directory with sdl3/ and imgui/ sources")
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
FetchContent_Declare(SDL3
  URL https://codeload.github.com/libsdl-org/SDL/zip/fa2c02bb6e21974a89ea9824bc53c9932abe5f9c
  URL_HASH SHA256=ab7a774d41332dc73e6cad6ed9cb14b91cb1de76497dca116be7080f069a703a
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_Declare(imgui_src
  URL https://codeload.github.com/ocornut/imgui/zip/f1cc2ae15e53a861a874c3034aae6798fde194ab
  URL_HASH SHA256=008e1f3398e1c6e4d317ae4a05d2dec597bd360f4f3717b1d96e9edb66dba34f
  DOWNLOAD_EXTRACT_TIMESTAMP TRUE)
FetchContent_MakeAvailable(SDL3 imgui_src)
find_package(OpenGL REQUIRED)

file(GLOB MMXCM_GAME_SOURCES CONFIGURE_DEPENDS ${CMAKE_SOURCE_DIR}/src/game/*.cpp ${CMAKE_SOURCE_DIR}/src/game/battle/*.cpp
     ${CMAKE_SOURCE_DIR}/src/game/efc/*.cpp ${CMAKE_SOURCE_DIR}/src/game/menu/*.cpp ${CMAKE_SOURCE_DIR}/src/game/snd/*.cpp)
file(GLOB MMXCM_PLATFORM_SOURCES CONFIGURE_DEPENDS
  ${CMAKE_SOURCE_DIR}/src/common/*.cpp
  ${CMAKE_SOURCE_DIR}/src/platform/*.cpp
  ${CMAKE_SOURCE_DIR}/src/platform/gx/*.cpp
  ${CMAKE_SOURCE_DIR}/src/platform/sdk/*.cpp
  ${CMAKE_SOURCE_DIR}/src/platform/sound/*.cpp)

add_executable(mmxcm WIN32 ${MMXCM_GAME_SOURCES} ${MMXCM_PLATFORM_SOURCES})
target_include_directories(mmxcm PRIVATE ${CMAKE_SOURCE_DIR}/src)
target_compile_definitions(mmxcm PRIVATE MMXCM_VERSION="${PROJECT_VERSION}" _CRT_SECURE_NO_WARNINGS NOMINMAX)
option(MMXCM_WIDTH_CHECK "Report mixed-size accesses to native game memory (debug aid)" OFF)
if(MMXCM_WIDTH_CHECK)
  target_compile_definitions(mmxcm PRIVATE MMXCM_WIDTH_CHECK)
endif()
target_link_libraries(mmxcm PRIVATE SDL3::SDL3-static OpenGL::GL)
if(MSVC)
  target_compile_options(mmxcm PRIVATE /W3 /permissive- /utf-8 /bigobj /wd4244 /wd4267 /wd4305 /Zi /Oy-)
  target_link_options(mmxcm PRIVATE /LARGEADDRESSAWARE /SUBSYSTEM:CONSOLE /DEBUG /OPT:REF /OPT:ICF)
endif()
set_target_properties(mmxcm PROPERTIES OUTPUT_NAME "MMXCM_PC")

install(TARGETS mmxcm RUNTIME DESTINATION .)
install(FILES README.md LICENSE THIRD_PARTY_NOTICES.md DESTINATION . OPTIONAL)
