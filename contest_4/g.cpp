#include <algorithm>
#include <iostream>
#include <vector>

struct Query {
  char type = 0;
  int value = 0;
};

void Update(std::vector<long long>& tree, int pos, int delta) {
  int n = static_cast<int>(tree.size());
  for (int i = pos; i < n; i = i | (i + 1)) {
    tree[i] += delta;
  }
}

long long GetPrefixSum(const std::vector<long long>& tree, int r) {
  long long sum = 0;
  for (int i = r; i >= 0; i = (i & (i + 1)) - 1) {
    sum += tree[i];
  }
  return sum;
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int q = 0;
  std::cin >> q;
  std::vector<Query> queries(q);
  std::vector<int> values(q);
  for (int i = 0; i < q; ++i) {
    std::cin >> queries[i].type >> queries[i].value;
    values[i] = queries[i].value;
  }
  std::sort(values.begin(), values.end());
  values.erase(std::unique(values.begin(), values.end()), values.end());

  std::vector<long long> tree(values.size());
  for (const Query& query : queries) {
    int pos = static_cast<int>(
        std::lower_bound(values.begin(), values.end(), query.value) -
        values.begin());
    if (query.type == '+') {
      Update(tree, pos, query.value);
    } else {
      std::cout << GetPrefixSum(tree, pos) << '\n';
    }
  }
  return 0;
}
