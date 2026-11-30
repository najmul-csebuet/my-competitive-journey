// https://leetcode.com/explore/interview/card/top-interview-questions-medium/103/backtracking/777/

#include <bits/stdc++.h>
using namespace std;

// Type Aliases
using ll = long long;
using vi = vector<int>;
using vc = vector<char>;
using vs = vector<string>;
using vvi = vector<vector<int>>;
using vll = vector<long long>;
using mii = map<int, int>;
using pii = pair<int, int>;
using umii = unordered_map<int, int>;

// Useful Macros
#define pb push_back
#define eb emplace_back
#define all(x) (x).begin(), (x).end()
#define sz(x) (int)(x).size()
#define rep(i, a, b) for (int i = (a); i < (b); ++i)
#define rep0(n) for (int i = 0; i < (n); ++i)
// Note: If you nest these, use different variable names or stick to the
// 3-parameter version.
#define repr(i, a, b) for (int i = (a) - 1; i >= (b); --i)

// O(m + n) space
// We can improve this to constant space
class Solution_AC {
 public:
  void setZeroes(vector<vector<int>>& matrix) {
    int m = sz(matrix), n = sz(matrix[0]);
    vi rows(m, -1);
    vi cols(n, -1);
    rep(i, 0, m) {
      rep(j, 0, n) {
        if (matrix[i][j] == 0) {
          rows[i] = 1;
          cols[j] = 1;
        }
      }
    }

    rep(row, 0, m) {
      if (rows[row] != 1) continue;
      // make this row as 0;
      rep(col, 0, n) { matrix[row][col] = 0; }
    }

    rep(col, 0, n) {
      if (cols[col] != 1) continue;
      // make this col as 0;
      rep(row, 0, m) { matrix[row][col] = 0; }
    }
  }
};

class Solution {
  void print(vvi& matrix) {
    int m = sz(matrix), n = sz(matrix[0]);
    rep(i, 0, m) {
      rep(j, 0, n) { cout << matrix[i][j] << ' '; }
      cout << endl;
    }
    cout << endl;
  }

 public:
  void setZeroes(vvi& matrix) {
    // print(matrix);

    int m = sz(matrix), n = sz(matrix[0]);
    bool firstRowHasZero = false, firstColHasZero = false;
    rep(col, 0, n) {
      if (matrix[0][col] == 0) {
        firstRowHasZero = true;
        break;
      }
    }

    rep(row, 0, m) {
      if (matrix[row][0] == 0) {
        firstColHasZero = true;
        break;
      }
    }

    // mark top row, col for each zero cell under the top row and col
    rep(i, 1, m) {
      rep(j, 1, n) {
        if (matrix[i][j] == 0) {
          matrix[i][0] = 0;
          matrix[0][j] = 0;
        }
      }
    }

    // print(matrix);

    // process each row except top row
    rep(row, 1, m) {
      if (matrix[row][0] != 0) continue;
      // make this row as 0;
      fill(all(matrix[row]), 0);
      // rep(col, 0, n) { matrix[row][col] = 0; }
    }

    // print(matrix);

    // process each col except first col
    rep(col, 1, n) {
      if (matrix[0][col] != 0) continue;
      // make this col as 0;
      rep(row, 0, m) { matrix[row][col] = 0; }
    }

    // print(matrix);

    // now process first row and col if needed
    if (firstRowHasZero) {
      bool flag = matrix[0][0] == 0;
      fill(all(matrix[0]), 0);
      if (flag) {
        rep(row, 0, m) { matrix[row][0] = 0; }
      }
    } else if (firstColHasZero) {
      rep(row, 0, m) { matrix[row][0] = 0; }
    }

    // print(matrix);
  }
};

struct TestCase {
  vvi input;
  vvi ans;
};

vector<TestCase> getTests() {
  TestCase case1 = {{{1, 1, 1}, {1, 0, 1}, {1, 1, 1}},
                    {{1, 0, 1}, {0, 0, 0}, {1, 0, 1}}};
  TestCase case2 = {{{0, 1, 2, 0}, {3, 4, 5, 2}, {1, 3, 1, 5}},
                    {{0, 0, 0, 0}, {0, 4, 5, 0}, {0, 3, 1, 0}}};
  TestCase case3 = {{{1, 0}}, {{0, 0}}};
  TestCase case4 = {{{1, 1, 0}, {1, 1, 1}, {1, 1, 1}},
                    {{0, 0, 0}, {1, 1, 0}, {1, 1, 0}}};
  TestCase case5 = {{{1}, {0}}, {{0}, {0}}};
  TestCase case6 = {{{1, 0, 3}}, {{0, 0, 0}}};

  // return {case6};
  return {case1, case2, case3, case4, case5, case6};
}

int main() {
  auto testCases = getTests();
  int successCount = 0;
  Solution solution;

  rep0(sz(testCases)) {
    auto& tc = testCases[i];
    solution.setZeroes(tc.input);

    if (tc.input == tc.ans) {
      ++successCount;
    } else {
      cout << "Failed Test case: " << i + 1 << endl;
    }
  }

  if (successCount == sz(testCases)) {
    cout << "\n\nAll passed!\n\n";
  }

  return 0;
}
