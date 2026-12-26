#include <catch2/catch_test_macros.hpp>

#include "commands/init.hpp"

#include <filesystem>
#include <fstream>

namespace fs = std::filesystem;

TEST_CASE("Repository initialises successfully") {
    const auto path = fs::temp_directory_path() / "minigit-test";

    fs::remove_all(path);
    fs::create_directories(path);

    const auto result = cmd::init(path);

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
