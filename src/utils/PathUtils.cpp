
#include "PathUtils.hpp"

#include <Windows.h>

#include <stdexcept>
#include <string>
#include <vector>

namespace utils
{
    std::filesystem::path getExecutablePath()
    {
        std::vector<wchar_t> buffer(1024);

        while (true)
        {
            DWORD length = GetModuleFileNameW(
                nullptr,
                buffer.data(),
                static_cast<DWORD>(buffer.size())
            );

            if (length == 0)
                throw std::runtime_error(
                    "Failed to get executable path."
                );

            if (length < buffer.size())
                return std::filesystem::path(
                    std::wstring(buffer.data(), length)
                );

            buffer.resize(buffer.size() * 2);
        }
    }

    std::filesystem::path findProjectRoot(
        const std::filesystem::path& startPath,
        std::string_view directoryName
    )
    {
        if (directoryName.empty())
            throw std::invalid_argument(
                "Directory name cannot be empty."
            );

        auto currentPath = std::filesystem::absolute(startPath);

        if (!std::filesystem::is_directory(currentPath))
            currentPath = currentPath.parent_path();

        const std::filesystem::path targetName(directoryName);

        while (!currentPath.empty())
        {
            if (currentPath.filename() == targetName)
                return currentPath;

            const auto parentPath = currentPath.parent_path();

            if (parentPath == currentPath)
                break;

            currentPath = parentPath;
        }

        throw std::runtime_error(
            "Project root directory not found: " +
            std::string(directoryName)
        );
    }
}
