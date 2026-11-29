#include <algorithm>
#include <deque>
#include <iostream>
#include <limits>
#include <vector>

int MinIndex(const std::vector<int>& a, int i, int j) {
  return a[i] <= a[j] ? i : j;
}

int FindMin(const std::vector<int>& a,
            const std::vector<std::vector<int>>& table,
            const std::vector<int>& logs, int l, int r) {
  if (l > r) {
    return static_cast<int>(a.size()) - 1;
  }
  int level = logs[r - l + 1];
  int len = 1 << level;
  return MinIndex(a, table[level][l], table[level][r - len + 1]);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  int q = 0;
  std::cin >> n >> q;
  std::vector<int> a(n + 1);
  a[n] = std::numeric_limits<int>::max();
  std::vector<int> logs(n + 1);
  for (int len = 2; len <= n; ++len) {
    logs[len] = logs[len / 2] + 1;
  }

  int levels = logs[n] + 1;
  std::vector<std::vector<int>> table(levels, std::vector<int>(n));
  for (int i = 0; i < n; ++i) {
    std::cin >> a[i];
    table[0][i] = i;
  }
  for (int level = 1; level < levels; ++level) {
    int len = 1 << level;
    std::deque<int> window;
    for (int i = 0; i < n; ++i) {
      if (!window.empty() && window.front() <= i - len) {
        window.pop_front();
      }
      while (!window.empty() && a[window.back()] > a[i]) {
        window.pop_back();
      }
      window.push_back(i);
      if (i >= len - 1) {
        table[level][i - len + 1] = window.front();
      }
    }
  }

  for (int query = 0; query < q; ++query) {
    int l = 0;
    int r = 0;
    std::cin >> l >> r;
    --l;
    --r;
    int first = FindMin(a, table, logs, l, r);
    int left = FindMin(a, table, logs, l, first - 1);
    int right = FindMin(a, table, logs, first + 1, r);
    std::cout << std::min(a[left], a[right]) << '\n';
  }
  return 0;
}
