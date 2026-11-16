#pragma once
#include <cstddef>
#include <cstdint>

namespace ciphergg::core {
constexpr std::uint32_t kZ80ClockHz = 3579545;
constexpr std::size_t kRamBytes = 8 * 1024;
constexpr std::size_t kCartBankBytes = 16 * 1024;
constexpr std::size_t kBiosBytes = 1024;
constexpr std::size_t kVramBytes = 16 * 1024;
constexpr std::size_t kCramBytes = 64;
constexpr unsigned kVdpWidth = 256;
constexpr unsigned kVdpHeight = 192;
constexpr unsigned kScreenWidth = 160;
constexpr unsigned kScreenHeight = 144;
constexpr unsigned kCropX = 48;
constexpr unsigned kCropY = 24;
constexpr std::size_t kMaximumRomBytes = 8 * 1024 * 1024;

// Portable Game Gear hardware definitions. Cycle accuracy remains unverified.
enum class RunState { NoCartridge, Ready, Paused };
struct Result {
    bool ok = false;
    const char* message = "";
    static Result success() { return {true, ""}; }
    static Result failure(const char* why) { return {false, why}; }
};
}
