#include <algorithm>
#include <deque>
#include <iostream>
#include <vector>

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  std::cin >> n;
  std::vector<int> a(n);
  long long total = 0;
  for (int& value : a) {
    std::cin >> value;
    total += value;
  }

  int k = (n + 1) / 2;
  std::vector<long long> sums(n);
  for (int i = 0; i < k; ++i) {
    sums[0] += a[i];
  }
  for (int i = 1; i < n; ++i) {
    sums[i] = sums[i - 1] - a[i - 1] + a[(i + k - 1) % n];
  }

  std::deque<int> q;
  long long ans = 0;
  for (int i = 0; i < n + k - 1; ++i) {
    while (!q.empty() && q.front() <= i - k) {
      q.pop_front();
    }
    while (!q.empty() && sums[q.back() % n] >= sums[i % n]) {
      q.pop_back();
    }
    q.push_back(i);
    if (i >= k - 1) {
      ans = std::max(ans, sums[q.front() % n]);
    }
  }

  std::cout << ans << ' ' << total - ans << '\n';
  return 0;
}
