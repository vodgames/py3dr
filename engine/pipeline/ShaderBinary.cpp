#include "ShaderBinary.hpp"

#include <fstream>

namespace py3d::pipeline {
namespace {

constexpr std::uint32_t kSpirvMagicNumber = 0x07230203;
constexpr std::size_t kBytesPerWord = sizeof(std::uint32_t);
constexpr std::size_t kBitsPerByte = 8;

std::uint32_t assembleWord(const std::vector<std::byte>& bytes, std::size_t wordIndex)
{
    const std::size_t byteOffset = wordIndex * kBytesPerWord;

    std::uint32_t word = 0;
    for (std::size_t byteIndex = 0; byteIndex < kBytesPerWord; ++byteIndex) {
        const std::uint32_t byteValue =
            static_cast<std::uint32_t>(bytes[byteOffset + byteIndex]);
        word |= byteValue << (byteIndex * kBitsPerByte);
    }
    return word;
}

std::vector<std::byte> readFileBytes(const std::filesystem::path& path)
{
    std::ifstream file(path, std::ios::binary | std::ios::ate);
    if (!file.is_open()) {
        return {};
    }

    const std::streamsize sizeBytes = file.tellg();
    if (sizeBytes <= 0) {
        return {};
    }

    std::vector<std::byte> bytes(static_cast<std::size_t>(sizeBytes));
    file.seekg(0);
    file.read(reinterpret_cast<char*>(bytes.data()), sizeBytes);
    if (!file.good()) {
        return {};
    }
    return bytes;
}

}

bool isValidShaderBinary(const std::vector<std::byte>& bytes)
{
    if (bytes.empty() || bytes.size() % kBytesPerWord != 0) {
        return false;
    }
    return assembleWord(bytes, 0) == kSpirvMagicNumber;
}

std::optional<ShaderBinary> makeShaderBinary(const std::vector<std::byte>& bytes)
{
    if (!isValidShaderBinary(bytes)) {
        return std::nullopt;
    }

    const std::size_t wordCount = bytes.size() / kBytesPerWord;
    ShaderBinary binary{};
    binary.words.reserve(wordCount);
    for (std::size_t wordIndex = 0; wordIndex < wordCount; ++wordIndex) {
        binary.words.push_back(assembleWord(bytes, wordIndex));
    }
    return binary;
}

std::optional<ShaderBinary> readShaderBinary(const std::filesystem::path& path)
{
    return makeShaderBinary(readFileBytes(path));
}

}
