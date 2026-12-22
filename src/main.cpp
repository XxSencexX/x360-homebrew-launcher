#include <algorithm>
#include <cctype>
#include <filesystem>
#include <iostream>
#include <string>
#include <vector>

namespace fs = std::filesystem;

struct GameEntry {
    std::string title;
    fs::path executable;
};

static std::string displayTitle(const fs::path& path) {
    auto name = path.stem().string();
    std::replace(name.begin(), name.end(), '_', ' ');
    std::replace(name.begin(), name.end(), '-', ' ');
    return name.empty() ? path.filename().string() : name;
}

static std::vector<GameEntry> scan(const fs::path& root) {
    std::vector<GameEntry> games;
    if (!fs::exists(root)) {
        return games;
    }

    for (const auto& item : fs::recursive_directory_iterator(root)) {
        if (!item.is_regular_file()) {
            continue;
        }
        auto extension = item.path().extension().string();
        std::transform(extension.begin(), extension.end(), extension.begin(),
                       [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        if (extension == ".xex") {
            games.push_back({displayTitle(item.path()), item.path()});
        }
    }

    std::sort(games.begin(), games.end(),
              [](const GameEntry& a, const GameEntry& b) { return a.title < b.title; });
    return games;
}

int main(int argc, char* argv[]) {
    const fs::path root = argc > 1 ? argv[1] : fs::path("games");
    const auto games = scan(root);

    std::cout << "X360 Homebrew Launcher " << LAUNCHER_VERSION << "\n";
    std::cout << "Catalog: " << fs::absolute(root).string() << "\n\n";

    if (games.empty()) {
        std::cout << "No .xex files found. Add homebrew builds under the catalog directory.\n";
        return 0;
    }

    for (std::size_t index = 0; index < games.size(); ++index) {
        std::cout << (index + 1) << ". " << games[index].title << "\n"
                  << "   " << games[index].executable.string() << "\n";
    }

    std::cout << "\nThis starter lists original homebrew executables.\n";
    std::cout << "Platform-specific launch hooks are intentionally kept separate.\n";
    return 0;
}
