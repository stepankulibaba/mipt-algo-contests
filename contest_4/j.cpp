#include <iostream>
#include <string>
#include <utility>
#include <vector>

using Matrix = std::vector<std::vector<int>>;

void Update(Matrix& tree, int x, int y) {
  int n = static_cast<int>(tree.size());
  for (int i = x; i < n; i = i | (i + 1)) {
    for (int j = y; j < n; j = j | (j + 1)) {
      ++tree[i][j];
    }
  }
}

int GetPrefixSum(const Matrix& tree, int x, int y) {
  int sum = 0;
  for (int i = x; i >= 0; i = (i & (i + 1)) - 1) {
    for (int j = y; j >= 0; j = (j & (j + 1)) - 1) {
      sum += tree[i][j];
    }
  }
  return sum;
}

int GetSum(const Matrix& tree, int x1, int y1, int x2, int y2) {
  if (x1 > x2) {
    std::swap(x1, x2);
  }
  if (y1 > y2) {
    std::swap(y1, y2);
  }
  return GetPrefixSum(tree, x2, y2) - GetPrefixSum(tree, x1 - 1, y2) -
         GetPrefixSum(tree, x2, y1 - 1) + GetPrefixSum(tree, x1 - 1, y1 - 1);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  int q = 0;
  std::cin >> n >> q;
  Matrix tree(n, std::vector<int>(n));
  for (int query = 0; query < q; ++query) {
    std::string cmd;
    int x = 0;
    int y = 0;
    std::cin >> cmd >> x >> y;
    if (cmd == "ADD") {
      Update(tree, x - 1, y - 1);
      continue;
    }
    int x2 = 0;
    int y2 = 0;
    std::cin >> x2 >> y2;
    std::cout << GetSum(tree, x - 1, y - 1, x2 - 1, y2 - 1) << '\n';
  }
  return 0;
}
