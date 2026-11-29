#include <iostream>
#include <vector>

int TakeFree(std::vector<int>& tree, int size, int rank) {
  int node = 1;
  while (node < size) {
    node *= 2;
    if (rank > tree[node]) {
      rank -= tree[node];
      ++node;
    }
  }
  int pos = node - size;
  while (node > 0) {
    --tree[node];
    node /= 2;
  }
  return pos;
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  std::vector<int> inversions;
  int count = 0;
  while (std::cin >> count) {
    inversions.push_back(count);
  }
  int n = static_cast<int>(inversions.size());
  int size = 1;
  while (size < n) {
    size *= 2;
  }

  std::vector<int> tree(2 * size);
  for (int i = 0; i < n; ++i) {
    tree[size + i] = 1;
  }
  for (int node = size - 1; node > 0; --node) {
    tree[node] = tree[2 * node] + tree[(2 * node) + 1];
  }

  std::vector<int> ans(n);
  for (int i = 0; i < n; ++i) {
    int pos = TakeFree(tree, size, inversions[i] + 1);
    ans[pos] = i - (pos - inversions[i]);
  }
  for (int i = 0; i < n; ++i) {
    if (i > 0) {
      std::cout << ' ';
    }
    std::cout << ans[i];
  }
  std::cout << '\n';
  return 0;
}
