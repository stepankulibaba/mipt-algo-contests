#include <algorithm>
#include <iostream>
#include <vector>

const int cMaxWeight = 1'000'000;
const int cNoGap = cMaxWeight + 1;

struct Node {
  long long sum = 0;
  long long need = 0;
  int count = 0;
  int first = 0;
  int last = 0;
  int gap = cNoGap;
};

Node Merge(const Node& left, const Node& right) {
  if (left.count == 0) {
    return right;
  }
  if (right.count == 0) {
    return left;
  }
  int gap = std::min({left.gap, right.gap, right.first - left.last});
  return {
      left.sum + right.sum,
      std::max(left.need, right.need - left.sum),
      left.count + right.count,
      left.first,
      right.last,
      gap,
  };
}

void Update(std::vector<Node>& tree, int size, int weight, int delta) {
  int node = size + weight - 1;
  int count = tree[node].count + delta;
  if (count == 0) {
    tree[node] = {};
  } else {
    int gap = count > 1 ? 0 : cNoGap;
    tree[node] = {1LL * weight * count, weight, count, weight, weight, gap};
  }
  for (node /= 2; node > 0; node /= 2) {
    int left = 2 * node;
    tree[node] = Merge(tree[left], tree[left + 1]);
  }
}

bool CanIdentify(const std::vector<Node>& tree, int node, int next,
                 int suffix_gap, long long& honey, int& remaining) {
  const Node& cur = tree[node];
  if (remaining <= 1 || cur.count == 0) {
    return true;
  }
  if (next != 0) {
    suffix_gap = std::min(suffix_gap, next - cur.last);
  }
  bool same_weight = cur.first == cur.last;
  if (cur.need <= honey || suffix_gap <= honey ||
      (same_weight && cur.gap <= honey)) {
    honey += cur.sum;
    remaining -= cur.count;
    return true;
  }
  if (same_weight) {
    return false;
  }

  int left = 2 * node;
  int right = left + 1;
  if (tree[right].count == 0) {
    return CanIdentify(tree, left, next, suffix_gap, honey, remaining);
  }
  int right_gap = std::min(suffix_gap, tree[right].gap);
  return CanIdentify(tree, left, tree[right].first, right_gap, honey,
                     remaining) &&
         CanIdentify(tree, right, next, suffix_gap, honey, remaining);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  int q = 0;
  std::cin >> n >> q;
  int size = 1;
  while (size < cMaxWeight) {
    size *= 2;
  }
  std::vector<Node> tree(2 * size);
  for (int i = 0; i < n; ++i) {
    int weight = 0;
    std::cin >> weight;
    Update(tree, size, weight, 1);
  }
  for (int i = 0; i <= q; ++i) {
    if (i > 0) {
      char op = 0;
      int weight = 0;
      std::cin >> op >> weight;
      Update(tree, size, weight, op == '+' ? 1 : -1);
    }
    long long honey = 0;
    int remaining = tree[1].count;
    bool possible = CanIdentify(tree, 1, 0, cNoGap, honey, remaining);
    if (possible) {
      std::cout << "Yes\n";
    } else {
      std::cout << "No\n";
    }
  }
  return 0;
}
