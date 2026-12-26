#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <print>

#include "commands/init.hpp"

int main(int argc, char *argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: minigit <command>\n";
        return EXIT_FAILURE;
    }

    const std::string command{argv[1]};

    if (command == "init") {
        std::cout << "Initialising repository...\n";
        const auto result = cmd::init(std::filesystem::current_path());
        if (!result) {
            std::println(stderr, "Error: {}", result.error());
            return EXIT_FAILURE;
        }
    } else {
        std::cerr << "Unknown command: " << command << '\n';
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}
