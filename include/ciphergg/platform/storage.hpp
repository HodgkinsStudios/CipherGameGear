#pragma once
#include "ciphergg/core/hardware.hpp"
#include <filesystem>
#include <vector>

namespace ciphergg::platform {
std::filesystem::path dataDirectory();
core::Result migrateLegacyData();
std::filesystem::path biosFile();
std::filesystem::path bindingsFile();
// Save is per ROM content, not filename. FNV-1a is a stable identifier, not security crypto.
std::filesystem::path saveFileForRom(const std::filesystem::path& rom);
core::Result readSramFile(const std::filesystem::path&, std::vector<std::uint8_t>& bytes);
core::Result writeSramFile(const std::filesystem::path&, const std::uint8_t* bytes, std::size_t size);
core::Result readEepromFile(const std::filesystem::path&, std::vector<std::uint8_t>& bytes);
core::Result writeEepromFile(const std::filesystem::path&, const std::uint8_t* bytes, std::size_t size);
core::Result readBios(const std::filesystem::path& source, std::vector<std::uint8_t>& bytes);
core::Result importBios(const std::filesystem::path& source);
}
