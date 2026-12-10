#include "read_files.h"

#include <vector>
#include <filesystem>
#include <fstream>
#include <string>

using namespace std;

optional<vector<string>> read_file(const string_view file_path) {
    const filesystem::path path(file_path);
    vector<string> lines;
    string line;

    if (!exists(path)) {
        return {};
    }

    ifstream file(path);

    while (getline(file, line)) {
        lines.emplace_back(line);
    }

    return { lines };
}
