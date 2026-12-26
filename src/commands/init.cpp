#include "commands/init.hpp"

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <print>

namespace cmd {
namespace fs = std::filesystem;

std::expected<void, std::string> init(fs::path path) {
    const fs::path minigit{path / ".minigit"};
    std::error_code ec;

    if (fs::exists(minigit)) {
        return std::unexpected(".minigit already exists");
    }

    fs::create_directories(minigit, ec);
    if (ec) {
        std::println(stderr, "error making {}", minigit.string());
        return std::unexpected(ec.message());
    }

    const fs::path objects{"objects"};
    fs::create_directory(minigit / objects, ec);
    if (ec) {
        return std::unexpected(ec.message());
    }

    const fs::path refs{"refs"};
    fs::create_directory(minigit / refs, ec);
    if (ec) {
        return std::unexpected(ec.message());
    }

    const fs::path heads{"heads"};
    fs::create_directory(minigit / refs / heads, ec);
    if (ec) {
        return std::unexpected(ec.message());
    }

    const fs::path head = minigit / "HEAD";
    std::ofstream output{head};
    if (!output) {
        return std::unexpected(std::format("failed to create file: {}", head.string()));
    }
    output << "ref: refs/heads/main";

    return {};
}

} // namespace cmd
