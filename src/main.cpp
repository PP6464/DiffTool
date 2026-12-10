#include <iostream>
#include "read_files.h"

using namespace std;

int main(const int argc, char** argv) {
    if (argc != 3) {
        cerr << "Usage: " << argv[0] << " <file_1> <file_2>\n";
        return 1;
    }

    const auto lines1 = read_file(argv[1]);
    const auto lines2 = read_file(argv[2]);

    if (lines1.has_value()) {
        for (auto& l : lines1.value()) {
            cout << l << endl;
        }
    }

    if (lines2.has_value()) {
        for (auto& l : lines2.value()) {
            cout << l << endl;
        }
    }

    return 0;
}
