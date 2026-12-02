#pragma once

#include "common/types.h"

#include <filesystem>
#include <string>
#include <vector>

// Writes an uncompressed (stored deflate) PNG. Rows top-down, RGBA8.
bool png_write_rgba(const std::string& path, const u8* rgba, int width, int height);
bool png_write_rgba(const std::filesystem::path& path, const u8* rgba, int width, int height);

// Writes a zlib-compressed PNG (level 1..9; texture dumps). Rows top-down, RGBA8.
bool png_write_rgba_z(const std::filesystem::path& path, const u8* rgba, int width, int height, int level);

// Reads a PNG into RGBA8 (rows top-down): every colour type at bit depths 1 to 16 without
// interlacing (16-bit samples keep their high byte; tRNS gives the alpha). False with `error` set
// otherwise.
bool png_read_rgba(const std::filesystem::path& path, std::vector<u8>& rgba, int& width, int& height,
                   std::string& error);
