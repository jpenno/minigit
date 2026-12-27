#pragma once

#include <algorithm>
#include <expected>
#include <filesystem>
#include <string>
#include <system_error>

namespace cmd {
std::expected<void, std::string> init(const std::filesystem::path &path);

class TempDirectoryGuard {
  public:
    explicit TempDirectoryGuard(std::filesystem::path path) : m_path(std::move(path)) {}

    ~TempDirectoryGuard() {
        if (m_active) {
            std::error_code error_code;
            std::filesystem::remove_all(m_path, error_code);
        }
    }

    TempDirectoryGuard(const TempDirectoryGuard &) = delete;
    TempDirectoryGuard &operator=(const TempDirectoryGuard &) = delete;

    void release() noexcept { m_active = false; }

  private:
    std::filesystem::path m_path;
    bool m_active{true};
};
} // namespace cmd
