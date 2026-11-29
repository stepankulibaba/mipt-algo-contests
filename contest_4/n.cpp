#include <algorithm>
#include <iostream>
#include <vector>

const int cMod = 1'000'000'000;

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

int FindKth(const std::vector<Node>& tree, int before, int after, int r,
            int k) {
  int l = 0;
  while (l < r) {
    int mid = l + ((r - l) / 2);
    int left_before = tree[before].left;
    int left_after = tree[after].left;
    int count = tree[left_after].count - tree[left_before].count;
    if (k < count) {
      before = left_before;
      after = left_after;
      r = mid;
    } else {
      k -= count;
      before = tree[before].right;
      after = tree[after].right;
      l = mid + 1;
    }
  }
  return l;
}

int Next(int value, int p, int q, int mod) {
  return static_cast<int>(((1LL * value * p) + q) % mod);
}

long long SumBlock(const std::vector<Node>& tree, const std::vector<int>& roots,
                   const std::vector<int>& values, int n) {
  int m = 0;
  int x = 0;
  int px = 0;
  int qx = 0;
  int y = 0;
  int py = 0;
  int qy = 0;
  int k = 0;
  int pk = 0;
  int qk = 0;
  std::cin >> m >> x >> px >> qx >> y >> py >> qy >> k >> pk >> qk;
  --x;
  --y;
  --k;
  int last = static_cast<int>(values.size()) - 1;
  long long sum = 0;
  for (int i = 0; i < m; ++i) {
    int l = std::min(x, y);
    int r = std::max(x, y);
    sum += values[FindKth(tree, roots[l], roots[r + 1], last, k)];
    if (i + 1 < m) {
      x = Next(l, px, qx, n);
      y = Next(r, py, qy, n);
      int len = std::max(x, y) - std::min(x, y) + 1;
      k = Next(k, pk, qk, len);
    }
  }
  return sum;
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  int first = 0;
  int p = 0;
  int q = 0;
  std::cin >> n >> first >> p >> q;
  std::vector<int> a(n);
  a[0] = first;
  for (int i = 1; i < n; ++i) {
    a[i] = Next(a[i - 1], p, q, cMod);
  }

  std::vector<int> values = a;
  std::sort(values.begin(), values.end());
  values.erase(std::unique(values.begin(), values.end()), values.end());
  int levels = 1;
  for (int size = 1; size < static_cast<int>(values.size()); size *= 2) {
    ++levels;
  }

  std::vector<Node> tree(1);
  tree.reserve((n * levels) + 1);
  std::vector<int> roots(n + 1);
  int last = static_cast<int>(values.size()) - 1;
  for (int i = 0; i < n; ++i) {
    int pos = static_cast<int>(
        std::lower_bound(values.begin(), values.end(), a[i]) - values.begin());
    roots[i + 1] = Update(tree, roots[i], 0, last, pos);
  }

  int blocks = 0;
  std::cin >> blocks;
  long long ans = 0;
  for (int i = 0; i < blocks; ++i) {
    ans += SumBlock(tree, roots, values, n);
  }
  std::cout << ans << '\n';
  return 0;
}
