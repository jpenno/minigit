#include "commands/init.hpp"

#include <filesystem>
#include <format>
#include <fstream>

namespace cmd {
namespace fs = std::filesystem;

std::expected<void, std::string> init(const fs::path &path) {
    const fs::path minigit{path / ".minigit"};
    std::error_code error_code;

    if (fs::exists(minigit, error_code)) {
        return std::unexpected(".minigit already exists");
    }
    if (error_code) {
        return std::unexpected(error_code.message());
    }

    fs::create_directories(minigit, error_code);
    if (error_code) {
        return std::unexpected(error_code.message());
    }

    const fs::path objects{"objects"};
    fs::create_directory(minigit / objects, error_code);
    if (error_code) {
        return std::unexpected(error_code.message());
    }

    const fs::path refs{"refs"};
    fs::create_directory(minigit / refs, error_code);
    if (error_code) {
        return std::unexpected(error_code.message());
    }

    const fs::path heads{"heads"};
    fs::create_directory(minigit / refs / heads, error_code);
    if (error_code) {
        return std::unexpected(error_code.message());
    }

    const fs::path head = minigit / "HEAD";
    std::ofstream output{head};
    if (!output) {
        return std::unexpected(std::format("failed to create file: {}", head.string()));
    }

    output << "ref: refs/heads/main";
    if (!output) {
        return std::unexpected(std::format("failed to write to file: {}", head.string()));
    }

    return {};
}

} // namespace cmd
