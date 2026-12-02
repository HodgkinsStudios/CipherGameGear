#pragma once
#include "ciphergg/core/hardware.hpp"
#include <cstdint>
#include <filesystem>
#include <vector>

namespace ciphergg::core {
// Extract exactly one Game Gear ROM from a ZIP container into memory.
// No archive contents are written to disk. The loader accepts stored/DEFLATE
// entries with a .gg, .bin, .rom or .sms suffix, preferring .gg.
Result readRomFromZip(const std::filesystem::path& archive,
                      std::vector<std::uint8_t>& rom, bool* smsMode=nullptr);
}
