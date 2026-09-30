// Baseline JPEG decoder for the Motion-JPEG frames of THP movies.
#pragma once

#include "common/types.h"

#include <cstddef>
#include <vector>

// Decodes a baseline (huffman, 8-bit) JPEG image into top-down RGBA8.
// THP frames store 0xFF bytes of the scan unescaped (`unstuffed`).
// Returns false on unsupported or malformed data.
bool jpeg_decode(const u8* data, size_t size, std::vector<u8>& rgba, int& width, int& height,
                 bool unstuffed = false);
