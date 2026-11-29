#include <iostream>
#include <vector>

void Update(std::vector<int>& tree, int pos, int delta) {
  int n = static_cast<int>(tree.size());
  for (int i = pos; i < n; i = i | (i + 1)) {
    tree[i] += delta;
  }
}

int GetPrefixSum(const std::vector<int>& tree, int r) {
  int sum = 0;
  for (int i = r; i >= 0; i = (i & (i + 1)) - 1) {
    sum += tree[i];
  }
  return sum;
}

int WithSign(int pos, int value) { return pos % 2 == 0 ? value : -value; }

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  std::cin >> n;
  std::vector<int> a(n);
  std::vector<int> tree(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> a[i];
    Update(tree, i, WithSign(i, a[i]));
  }

  int q = 0;
  std::cin >> q;
  for (int query = 0; query < q; ++query) {
    int type = 0;
    std::cin >> type;
    if (type == 0) {
      int pos = 0;
      int value = 0;
      std::cin >> pos >> value;
      --pos;
      Update(tree, pos, WithSign(pos, value - a[pos]));
      a[pos] = value;
      continue;
    }

    int l = 0;
    int r = 0;
    std::cin >> l >> r;
    --l;
    int sum = GetPrefixSum(tree, r - 1) - GetPrefixSum(tree, l - 1);
    std::cout << WithSign(l, sum) << '\n';
  }
  return 0;
}
