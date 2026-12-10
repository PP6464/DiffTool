#ifndef DIFF_TOOL_READ_FILE_H
#define DIFF_TOOL_READ_FILE_H

#include <filesystem>
#include <optional>
#include <string>
#include <vector>

using namespace std;

/// Reads the file at the given path and returns a vector
/// of the lines. This fails if the file does not exist.
optional<vector<string>> read_file(string_view file_path);

#endif //DIFF_TOOL_READ_FILE_H
