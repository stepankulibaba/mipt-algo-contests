#include <iostream>
#include <vector>

struct Node {
  int left = 0;
  int right = 0;
  int count = 0;
};

int Update(std::vector<Node>& tree, int root, int l, int r, int pos) {
  int id = static_cast<int>(tree.size());
  Node copy = tree[root];
  ++copy.count;
  tree.push_back(copy);
  if (l < r) {
    int mid = l + ((r - l) / 2);
    if (pos <= mid) {
      tree[id].left = Update(tree, copy.left, l, mid, pos);
    } else {
      tree[id].right = Update(tree, copy.right, mid + 1, r, pos);
    }
  }
  return id;
}

int CountAtMost(const std::vector<Node>& tree, int before, int after, int l,
                int r, int value) {
  if (value < l || before == after) {
    return 0;
  }
  if (r <= value) {
    return tree[after].count - tree[before].count;
  }
  int mid = l + ((r - l) / 2);
  return CountAtMost(tree, tree[before].left, tree[after].left, l, mid, value) +
         CountAtMost(tree, tree[before].right, tree[after].right, mid + 1, r,
                     value);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  int q = 0;
  std::cin >> n >> q;
  int levels = 1;
  for (int size = 1; size < n; size *= 2) {
    ++levels;
  }
  std::vector<Node> tree(1);
  tree.reserve((n * levels) + 1);
  std::vector<int> roots(n + 1);
  for (int i = 1; i <= n; ++i) {
    int value = 0;
    std::cin >> value;
    roots[i] = Update(tree, roots[i - 1], 1, n, value);
  }

  for (int query = 0; query < q; ++query) {
    int l = 0;
    int r = 0;
    int x = 0;
    int y = 0;
    std::cin >> l >> r >> x >> y;
    int before = roots[l - 1];
    int after = roots[r];
    int ans = CountAtMost(tree, before, after, 1, n, y) -
              CountAtMost(tree, before, after, 1, n, x - 1);
    std::cout << ans << '\n';
  }
  return 0;
}
