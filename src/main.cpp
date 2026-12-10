#include "diff.h"
#include "read_files.h"
#include <iostream>

using namespace std;

int main(const int argc, char **argv) {
  if (argc != 3) {
    cerr << "Usage: " << argv[0] << " <file_1> <file_2>\n";
    return 1;
  }

  const auto contents1 = read_file(argv[1]);
  const auto contents2 = read_file(argv[2]);

  if (!contents1.has_value()) {
    cerr << "Error opening file at path: " << argv[1] << "\n";
    return 1;
  }

  if (!contents2.has_value()) {
    cerr << "Error opening file at path: " << argv[2] << "\n";
    return 1;
  }

  const auto lines1 = contents1.value();
  const auto lines2 = contents2.value();

  vector<Edit> edits = diff_lines(lines1, lines2);

  for (auto &edit: edits) {
    if (edit.op == Op::Keep) {
      cout << "  " << lines1[edit.a_idx] << "\n";
    }

    if (edit.op == Op::Insert) {
      cout << "+ " << lines2[edit.b_idx] << "\n";
    }

    if (edit.op == Op::Delete) {
      cout << "- " << lines1[edit.a_idx] << "\n";
    }
  }

  return 0;
}
