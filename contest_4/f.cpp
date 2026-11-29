#include <algorithm>
#include <iostream>
#include <utility>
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

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  std::cin >> n;
  std::vector<std::pair<int, int>> segments(n);
  std::vector<int> ends(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> segments[i].first >> segments[i].second;
    ends[i] = segments[i].second;
  }
  std::sort(ends.begin(), ends.end());
  ends.erase(std::unique(ends.begin(), ends.end()), ends.end());
  std::sort(segments.begin(), segments.end(), [](const auto& a, const auto& b) {
    if (a.first != b.first) {
      return a.first > b.first;
    }
    return a.second < b.second;
  });

  std::vector<int> tree(ends.size());
  long long ans = 0;
  for (int i = 0; i < n;) {
    int j = i + 1;
    while (j < n && segments[j] == segments[i]) {
      ++j;
    }
    int pos = static_cast<int>(
        std::lower_bound(ends.begin(), ends.end(), segments[i].second) -
        ends.begin());
    int count = j - i;
    ans += 1LL * count * GetPrefixSum(tree, pos);
    Update(tree, pos, count);
    i = j;
  }
  std::cout << ans << '\n';
  return 0;
}
