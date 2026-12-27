#include "commands/init.hpp"
#include "utility.hpp"

#include <filesystem>
#include <format>
#include <fstream>

namespace cmd {
namespace fs = std::filesystem;

std::expected<void, std::string> init(const fs::path &path) {
    const fs::path minigit{path / ".minigit"};
    const fs::path temp{path / ".minigit.tmp"};

    std::error_code error_code;

    if (fs::exists(minigit, error_code)) {
        return std::unexpected(".minigit already exists");
    }
    if (error_code) {
        return std::unexpected(error_code.message());
    }

    // Clean up an old temporary directory, if present.
    fs::remove_all(temp, error_code);
    if (error_code) {
        return std::unexpected(error_code.message());
    }

    TempDirectoryGuard guard{temp};

    fs::create_directories(temp, error_code);
    if (error_code) {
        return std::unexpected(error_code.message());
    }

    fs::create_directories(temp / "objects", error_code);
    if (error_code) {
        return std::unexpected(error_code.message());
    }

    fs::create_directories(temp / "refs" / "heads", error_code);
    if (error_code) {
        return std::unexpected(error_code.message());
    }

    const fs::path head = temp / "HEAD";
    std::ofstream output{head};

    if (!output) {
        return std::unexpected(std::format("failed to create file: {}", head.string()));
    }

    output << "ref: refs/heads/main\n";
    output.close();

    if (!output) {
        return std::unexpected(std::format("failed to write to file: {}", head.string()));
    }

    fs::rename(temp, minigit, error_code);

    // Commit: rename temporary directory into place.
    if (error_code) {
        return std::unexpected("Failed to finalise repository: " + error_code.message());
    }

    guard.release();

    return {};
}

} // namespace cmd
