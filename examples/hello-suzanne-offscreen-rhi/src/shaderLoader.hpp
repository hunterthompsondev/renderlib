#pragma once

#include <filesystem>
#include <fstream>
#include <utility>
#include <vector>

inline std::vector<std::byte> readFileToBytes(const std::string &path)
{
    std::ifstream file(path, std::ios::ate | std::ios::binary);
    if (!file.is_open())
    {
        throw std::runtime_error("Failed to open file: " + path);
    }

    size_t fileSize = static_cast<size_t>(file.tellg());
    std::vector<std::byte> buffer(fileSize);

    file.seekg(0);
    file.read(reinterpret_cast<char *>(buffer.data()), fileSize);

    return buffer;
}

inline std::pair<std::vector<std::byte>, std::vector<std::byte>> loadShader()
{
    std::filesystem::path shaderDir =
        std::filesystem::canonical("/proc/self/exe").parent_path() / "resources" / "shaders";
    std::string vertPath = shaderDir / "suzanne.vert.spv";
    std::string fragPath = shaderDir / "suzanne.frag.spv";
    return {readFileToBytes(vertPath), readFileToBytes(fragPath)};
}
