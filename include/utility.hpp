#pragma once

#include <filesystem>
#include <system_error>
#include <utility>

class TempDirectoryGuard {
  public:
    explicit TempDirectoryGuard(std::filesystem::path path) : m_path(std::move(path)) {}

    ~TempDirectoryGuard() noexcept {
        if (m_active) {
            std::error_code error_code;
            std::filesystem::remove_all(m_path, error_code);
        }
    }

    TempDirectoryGuard(const TempDirectoryGuard &) = delete;
    TempDirectoryGuard &operator=(const TempDirectoryGuard &) = delete;
    TempDirectoryGuard(TempDirectoryGuard &&) = delete;
    TempDirectoryGuard &operator=(TempDirectoryGuard &&) = delete;

    void release() noexcept { m_active = false; }

  private:
    std::filesystem::path m_path;
    bool m_active{true};
};
