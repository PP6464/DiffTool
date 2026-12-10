#include "diff.h"
#include <algorithm>
#include <string>
#include <unordered_map>

using namespace std;

/// Maps lines to ids (a "hash") for faster comparison
static vector<int> lines_to_int_ids(const vector<string> &lines,
                                    unordered_map<string, int> &ids) {
  vector<int> out;
  out.reserve(lines.size());

  for (const auto &line : lines) {
    auto [it, inserted] = ids.try_emplace(line, static_cast<int>(ids.size()));

    out.push_back(it->second);
  }

  return out;
}

vector<Edit> diff_lines(const vector<string> &a, const vector<string> &b) {
  const size_t la = a.size();
  const size_t lb = b.size();

  unordered_map<string, int> ids;
  const vector<int> A = lines_to_int_ids(a, ids);
  const vector<int> B = lines_to_int_ids(b, ids);

  // lcs_table[i][j] = lcs(a[i..], b[j..]).size()
  vector<int> lcs_table((la + 1) * (lb + 1), 0);
  auto table_index = [&](size_t row, size_t col) -> int & {
    return lcs_table[row * (lb + 1) + col];
  };

  // Note that this checks against i and then decrements i before reaching
  // the start of the loop, hence i never OOB, and we also hit the case
  // where i == 0 because 1-- > 0 is true then i = 0 BEFORE the loop starts.

  // Similar reasoning for j.
  for (size_t i = la; i-- > 0;) {
    for (size_t j = lb; j-- > 0;) {
      if (A[i] == B[j]) {
        table_index(i, j) = table_index(i + 1, j + 1) + 1;
      } else {
        table_index(i, j) = max(table_index(i, j + 1), table_index(i + 1, j));
      }
    }
  }

  vector<Edit> edits;

  // We want to produce a minimal sequence of line edits to get from A to B.
  // A sequence of edits corresponds to walking from (0, 0) to (la, lb)
  // along our table. At a given point (i, j) we move as follows:
  // - A[i] == B[j]: move to (i + 1, j + 1), as we want to keep this line.
  // - lcs_table[i+1][j] > lcs_table[i][j+1]: A[i] only in A so we delete the line from A - move to (i + 1, j).
  // - otherwise: we need to insert the line B[j] into A at this point - move to (i, j + 1).
  size_t i = 0;
  size_t j = 0;

  while (i < la && j < lb) {
    if (A[i] == B[j]) {
      edits.emplace_back(Op::Keep, i++, j++);
    } else if (table_index(i+1, j) > table_index(i, j+1)) {
      edits.emplace_back(Op::Delete, i++, j);
    } else {
      edits.emplace_back(Op::Insert, i, j++);
    }
  }

  // If there is anything left only in A, we delete it
  while (i < la) {
    edits.emplace_back(Op::Delete, i++, j);
  }

  // If there is anything left only in B, we insert it
  while (j < lb) {
    edits.emplace_back(Op::Insert, i, j++);
  }

  return edits;
}
