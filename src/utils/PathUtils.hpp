#pragma once

#include <filesystem>
#include <string_view>

namespace utils
{
    /*!
     *  @brief Returns the absolute path to the running executable.
     */
    std::filesystem::path getExecutablePath();

    /*!
     *  @brief Searches parent directories for a directory with the specified name.
     *  @param startPath Starting path.
     *  @param directoryName Name of the directory to find.
     *  @return Absolute path to the found directory.
     *  @throws std::invalid_argument If directoryName is empty.
     *  @throws std::runtime_error If the directory is not found.
     */
    std::filesystem::path findProjectRoot(
        const std::filesystem::path& startPath,
        std::string_view directoryName
    );
}
