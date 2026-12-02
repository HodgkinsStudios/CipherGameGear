#include "ciphergg/core/rom_archive.hpp"
#include <zlib.h>
#include <algorithm>
#include <array>
#include <cctype>
#include <fstream>
#include <limits>
#include <string>
#include <vector>

namespace ciphergg::core {
namespace {
constexpr std::uint64_t kMaxRomSize = 8u * 1024u * 1024u;
constexpr std::uint64_t kMaxCompressedRom = kMaxRomSize + (kMaxRomSize / 16u) + 65536u;
constexpr std::uint32_t kLocalMagic = 0x04034b50u;
constexpr std::uint32_t kCentralMagic = 0x02014b50u;
constexpr std::uint32_t kEndMagic = 0x06054b50u;

std::uint16_t le16(const std::uint8_t* p) {
    return static_cast<std::uint16_t>(p[0] | (std::uint16_t(p[1]) << 8));
}
std::uint32_t le32(const std::uint8_t* p) {
    return std::uint32_t(le16(p)) | (std::uint32_t(le16(p + 2)) << 16);
}
bool readAt(std::ifstream& f, std::uint64_t offset, void* dst, std::size_t size,
            std::uint64_t fileSize) {
    if (offset > fileSize || size > fileSize - offset ||
        offset > static_cast<std::uint64_t>(std::numeric_limits<std::streamoff>::max()))
        return false;
    f.clear();
    f.seekg(static_cast<std::streamoff>(offset));
    return bool(f.read(static_cast<char*>(dst), static_cast<std::streamsize>(size)));
}
std::string asciiLower(std::string s) {
    for (char& c : s) {
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c + ('a' - 'A'));
    }
    return s;
}
int romPriority(const std::string& fileName) {
    if (fileName.empty() || fileName.back() == '/' || fileName.back() == '\\') return -1;
    const std::string name = asciiLower(fileName);
    // Ignore AppleDouble metadata rather than choosing it as a ROM.
    if (name.find("__macosx/") == 0 || name.find("/._") != std::string::npos ||
        name.find("._") == 0) return -1;
    const auto pos = name.find_last_of('.');
    if (pos == std::string::npos) return -1;
    const auto ext = name.substr(pos);
    if (ext == ".gg") return 0;
    if (ext == ".bin") return 1;
    if (ext == ".rom") return 2;
    if (ext == ".sms") return 3;
    return -1;
}
struct Entry {
    std::string name;
    std::uint32_t offset = 0;
    std::uint32_t crc = 0;
    std::uint32_t compressed = 0;
    std::uint32_t uncompressed = 0;
    std::uint16_t method = 0;
    std::uint16_t flags = 0;
    int priority = 99;
};
}

Result readRomFromZip(const std::filesystem::path& archive,
                      std::vector<std::uint8_t>& rom, bool* smsMode) {
    std::ifstream f(archive, std::ios::binary | std::ios::ate);
    if (!f) return Result::failure("Cannot open ZIP archive.");
    const auto end = f.tellg();
    if (end < 22) return Result::failure("ZIP archive is too small.");
    const auto fileSize = static_cast<std::uint64_t>(end);
    // The last ZIP End of Central Directory record may have a 65535-byte comment.
    const auto tailSize = static_cast<std::size_t>(std::min<std::uint64_t>(fileSize, 22u + 65535u));
    std::vector<std::uint8_t> tail(tailSize);
    if (!readAt(f, fileSize - tailSize, tail.data(), tailSize, fileSize))
        return Result::failure("Cannot read ZIP directory.");
    std::size_t endAt = tailSize;
    for (std::size_t i = tailSize - 22; ; --i) {
        if (le32(tail.data() + i) == kEndMagic &&
            i + 22u + le16(tail.data() + i + 20) == tailSize) { endAt = i; break; }
        if (i == 0) break;
    }
    if (endAt == tailSize) return Result::failure("ZIP central directory is missing or corrupt.");
    const auto* eocd = tail.data() + endAt;
    const auto entries = le16(eocd + 10);
    const auto centralSize = le32(eocd + 12);
    const auto centralOffset = le32(eocd + 16);
    if (entries == 0xffff || le16(eocd + 8) == 0xffff ||
        centralSize == 0xffffffffu || centralOffset == 0xffffffffu)
        return Result::failure("ZIP64 archives are not supported.");
    if (le16(eocd + 4) != 0 || le16(eocd + 6) != 0 ||
        le16(eocd + 8) != entries)
        return Result::failure("Multi-disk ZIP archives are not supported.");
    const auto endOffset = fileSize - tailSize + endAt;
    if (std::uint64_t(centralOffset) + centralSize > endOffset)
        return Result::failure("Invalid ZIP central directory offset.");

    Entry selected;
    bool found = false;
    std::uint64_t cursor = centralOffset;
    const auto centralEnd = std::uint64_t(centralOffset) + centralSize;
    for (std::uint32_t index = 0; index < entries; ++index) {
        std::array<std::uint8_t, 46> h{};
        if (cursor > centralEnd || centralEnd - cursor < h.size() ||
            !readAt(f, cursor, h.data(), h.size(), fileSize) || le32(h.data()) != kCentralMagic)
            return Result::failure("Corrupt ZIP central directory entry.");
        const auto nameSize = le16(h.data() + 28);
        const auto extraSize = le16(h.data() + 30);
        const auto commentSize = le16(h.data() + 32);
        const auto next = cursor + h.size() + nameSize + extraSize + commentSize;
        if (next > centralEnd) return Result::failure("Truncated ZIP central directory.");
        std::string name(nameSize, '\0');
        if (!readAt(f, cursor + h.size(), name.data(), name.size(), fileSize))
            return Result::failure("Cannot read ZIP entry name.");
        cursor = next;
        const auto priority = romPriority(name);
        if (priority < 0) continue;
        Entry candidate;
        candidate.name = std::move(name);
        candidate.priority = priority;
        candidate.flags = le16(h.data() + 8);
        candidate.method = le16(h.data() + 10);
        candidate.crc = le32(h.data() + 16);
        candidate.compressed = le32(h.data() + 20);
        candidate.uncompressed = le32(h.data() + 24);
        candidate.offset = le32(h.data() + 42);
        // Deterministic: favor .gg then .bin then .rom then .sms; on a tie, alphabetic filename.
        if (!found || candidate.priority < selected.priority ||
            (candidate.priority == selected.priority && asciiLower(candidate.name) < asciiLower(selected.name))) {
            selected = std::move(candidate);
            found = true;
        }
    }
    if (!found) return Result::failure("ZIP archive contains no .gg, .bin, .rom or .sms cartridge.");
    if (selected.flags & 1u) return Result::failure("Encrypted ZIP ROM entries are not supported.");
    if (selected.method != 0 && selected.method != 8)
        return Result::failure("ZIP ROM must use Stored or Deflate compression.");
    if (selected.uncompressed == 0 || selected.uncompressed > kMaxRomSize ||
        selected.compressed > kMaxCompressedRom)
        return Result::failure("ZIP ROM entry must decompress to 1 through 8 MiB.");
    if (selected.method == 0 && selected.compressed != selected.uncompressed)
        return Result::failure("Stored ZIP ROM entry has inconsistent lengths.");

    std::array<std::uint8_t, 30> local{};
    if (!readAt(f, selected.offset, local.data(), local.size(), fileSize) ||
        le32(local.data()) != kLocalMagic)
        return Result::failure("ZIP ROM local file header is missing.");
    if (le16(local.data() + 8) != selected.method || le16(local.data() + 6) != selected.flags)
        return Result::failure("ZIP ROM entry headers disagree.");
    const auto fileNameLength = le16(local.data() + 26);
    const auto extraLength = le16(local.data() + 28);
    if (fileNameLength != selected.name.size())
        return Result::failure("ZIP ROM filename mismatch.");
    std::string localName(fileNameLength, '\0');
    if (!readAt(f, std::uint64_t(selected.offset) + local.size(), localName.data(), localName.size(), fileSize) ||
        localName != selected.name)
        return Result::failure("ZIP ROM local filename mismatch.");
    const auto dataOffset = std::uint64_t(selected.offset) + local.size() + fileNameLength + extraLength;
    if (dataOffset > fileSize || selected.compressed > fileSize - dataOffset ||
        dataOffset + selected.compressed > centralOffset)
        return Result::failure("ZIP ROM compressed bytes are truncated.");
    std::vector<std::uint8_t> compressed(selected.compressed);
    if (!readAt(f, dataOffset, compressed.data(), compressed.size(), fileSize))
        return Result::failure("Cannot read compressed ROM bytes.");
    // Extra output byte detects archives lying about their uncompressed length.
    std::vector<std::uint8_t> decoded(std::size_t(selected.uncompressed) + 1u);
    if (selected.method == 0) {
        std::copy(compressed.begin(), compressed.end(), decoded.begin());
    } else {
        z_stream stream{};
        stream.next_in = compressed.data();
        stream.avail_in = static_cast<uInt>(compressed.size());
        stream.next_out = decoded.data();
        stream.avail_out = static_cast<uInt>(decoded.size());
        if (inflateInit2(&stream, -MAX_WBITS) != Z_OK)
            return Result::failure("Cannot initialize ZIP Deflate decoder.");
        const int status = inflate(&stream, Z_FINISH);
        const auto written = stream.total_out;
        const auto consumed = stream.total_in;
        inflateEnd(&stream);
        if (status != Z_STREAM_END || written != selected.uncompressed || consumed != selected.compressed)
            return Result::failure("Corrupt ZIP ROM compressed data or size mismatch.");
    }
    decoded.resize(selected.uncompressed);
    auto checksum = crc32(0L, Z_NULL, 0);
    checksum = crc32(checksum, decoded.data(), static_cast<uInt>(decoded.size()));
    if (checksum != selected.crc) return Result::failure("ZIP ROM CRC-32 verification failed.");
    if(smsMode){const auto n=asciiLower(selected.name);*smsMode=n.size()>=4 && n.substr(n.size()-4)==".sms";}
    rom.swap(decoded);
    return Result::success();
}
}
