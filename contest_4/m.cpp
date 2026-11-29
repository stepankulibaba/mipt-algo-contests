#include <iostream>
#include <string>
#include <vector>

struct Node {
  int left = 0;
  int right = 0;
  int value = 0;
};

int Build(std::vector<Node>& tree, const std::vector<int>& a, int l, int r) {
  int id = static_cast<int>(tree.size());
  tree.push_back({});
  if (l == r) {
    tree[id].value = a[l];
  } else {
    int mid = l + ((r - l) / 2);
    tree[id].left = Build(tree, a, l, mid);
    tree[id].right = Build(tree, a, mid + 1, r);
  }
  return id;
}

int Update(std::vector<Node>& tree, int root, int l, int r, int pos,
           int value) {
  int id = static_cast<int>(tree.size());
  Node copy = tree[root];
  tree.push_back(copy);
  if (l == r) {
    tree[id].value = value;
  } else {
    int mid = l + ((r - l) / 2);
    if (pos <= mid) {
      tree[id].left = Update(tree, copy.left, l, mid, pos, value);
    } else {
      tree[id].right = Update(tree, copy.right, mid + 1, r, pos, value);
    }
  }
  return id;
}

int Get(const std::vector<Node>& tree, int root, int l, int r, int pos) {
  while (l < r) {
    int mid = l + ((r - l) / 2);
    if (pos <= mid) {
      root = tree[root].left;
      r = mid;
    } else {
      root = tree[root].right;
      l = mid + 1;
    }
  }
  return tree[root].value;
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  std::cin >> n;
  std::vector<int> a(n);
  for (int& value : a) {
    std::cin >> value;
  }
  std::vector<Node> tree;
  std::vector<int> roots(1);
  roots.push_back(Build(tree, a, 0, n - 1));

  int q = 0;
  std::cin >> q;
  for (int query = 0; query < q; ++query) {
    std::string cmd;
    int version = 0;
    int pos = 0;
    std::cin >> cmd >> version >> pos;
    --pos;
    if (cmd == "create") {
      int value = 0;
      std::cin >> value;
      roots.push_back(Update(tree, roots[version], 0, n - 1, pos, value));
    } else {
      std::cout << Get(tree, roots[version], 0, n - 1, pos) << '\n';
    }
  }
  return 0;
}
