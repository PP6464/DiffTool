#ifndef DIFF_TOOL_DIFF_H
#define DIFF_TOOL_DIFF_H

#include <cstddef>
#include <string>
#include <vector>
using namespace std;

enum class Op { Keep, Insert, Delete };
struct Edit {
  Op op;
  size_t a_idx;
  size_t b_idx;

  Edit(Op op, size_t a_idx, size_t b_idx) {
    this->op = op;
    this->a_idx = a_idx;
    this->b_idx = b_idx;
  }
};

/// Returns the edits from file A to file B.
[[nodiscard]] vector<Edit> diff_lines(const vector<string> &a,
                                      const vector<string> &b);

#endif // DIFF_TOOL_DIFF_H
