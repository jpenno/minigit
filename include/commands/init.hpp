#pragma once

#include <expected>
#include <filesystem>
#include <string>

namespace cmd {
std::expected<void, std::string> init(const std::filesystem::path &path);

}
