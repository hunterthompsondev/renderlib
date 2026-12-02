#pragma once

#include <cstddef>
#include <fstream>
#include <stdexcept>
#include <vector>

inline std::vector<std::byte> loadFile(const char *filename)
{
    std::ifstream file(filename, std::ios::binary);

    if (!file)
        throw std::runtime_error("Failed to open file");

    file.seekg(0, std::ios::end);
    auto size = file.tellg();

    if (size < 0)
        throw std::runtime_error("Failed to determine file size");

    file.seekg(0, std::ios::beg);

    std::vector<std::byte> buffer(static_cast<size_t>(size));

    if (!buffer.empty() && !file.read(reinterpret_cast<char *>(buffer.data()), size))
    {
        throw std::runtime_error("Failed to read file");
    }

    return buffer;
}
