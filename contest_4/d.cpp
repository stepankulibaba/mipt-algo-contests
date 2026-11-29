#include <algorithm>
#include <iostream>
#include <vector>

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  int q = 0;
  std::cin >> n >> q;
  int size = 1;
  while (size < n) {
    size *= 2;
  }
  std::vector<int> tree(2 * size, -1);
  for (int i = 0; i < n; ++i) {
    std::cin >> tree[size + i];
  }
  for (int node = size - 1; node > 0; --node) {
    tree[node] = std::max(tree[2 * node], tree[(2 * node) + 1]);
  }

  for (int query = 0; query < q; ++query) {
    int type = 0;
    int pos = 0;
    int value = 0;
    std::cin >> type >> pos >> value;
    int leaf = size + pos - 1;
    if (type == 0) {
      tree[leaf] = value;
      for (int node = leaf / 2; node > 0; node /= 2) {
        tree[node] = std::max(tree[2 * node], tree[(2 * node) + 1]);
      }
      continue;
    }

    int node = leaf;
    while (node > 0 && tree[node] < value) {
      while (node % 2 == 1) {
        node /= 2;
      }
      if (node > 0) {
        ++node;
      }
    }

    if (node == 0) {
      std::cout << -1 << '\n';
      continue;
    }
    while (node < size) {
      node *= 2;
      if (tree[node] < value) {
        ++node;
      }
    }
    std::cout << node - size + 1 << '\n';
  }
  return 0;
}
