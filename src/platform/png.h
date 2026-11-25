#pragma once

#include "common/types.h"

#include <filesystem>
#include <string>

// Writes an uncompressed (stored deflate) PNG. Rows top-down, RGBA8.
bool png_write_rgba(const std::string& path, const u8* rgba, int width, int height);
bool png_write_rgba(const std::filesystem::path& path, const u8* rgba, int width, int height);
