#include <catch2/catch_test_macros.hpp>

#include "commands/init.hpp"
#include "utility.hpp"

#include <filesystem>
#include <fstream>
#include <print>

namespace fs = std::filesystem;

TEST_CASE("Repository initialises successfully") {
    const auto path = fs::temp_directory_path() / "minigit-test";

    fs::remove_all(path);
    fs::create_directories(path);

    std::println("path: {}", path.string());
    const auto result = cmd::init(path);
    if (!result) {
        std::println("error: {}", result.error());
    }

    REQUIRE(result.has_value());

    REQUIRE(fs::exists(path / ".minigit"));
    REQUIRE(fs::exists(path / ".minigit" / "objects"));
    REQUIRE(fs::exists(path / ".minigit" / "refs"));
    REQUIRE(fs::exists(path / ".minigit" / "refs" / "heads"));
    REQUIRE(fs::exists(path / ".minigit" / "HEAD"));

    fs::remove_all(path);
}

TEST_CASE("Repository HEAD points to main branch") {
    const auto path = fs::temp_directory_path() / "minigit-head-test";

    fs::remove_all(path);
    fs::create_directories(path);

    const auto result = cmd::init(path);

    REQUIRE(result.has_value());

    std::ifstream head{path / ".minigit" / "HEAD"};

    REQUIRE(head.is_open());

    std::string contents;
    std::getline(head, contents);

    REQUIRE(contents == "ref: refs/heads/main");

    fs::remove_all(path);
}

TEST_CASE("TempDirectoryGuard removes directory on destruction") {
    const auto temp = fs::temp_directory_path() / "minigit_guard_test";

    fs::create_directories(temp);

    {
        TempDirectoryGuard guard{temp};
    }

    REQUIRE_FALSE(fs::exists(temp));
}

TEST_CASE("TempDirectoryGuard preserves directory when released") {
    const auto temp = fs::temp_directory_path() / "minigit_guard_test";

    fs::create_directories(temp);

    {
        TempDirectoryGuard guard{temp};
        guard.release();
    }

    REQUIRE(fs::exists(temp));

    fs::remove_all(temp);
}
