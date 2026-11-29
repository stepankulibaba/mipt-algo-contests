#include <algorithm>
#include <iostream>
#include <stack>
#include <vector>

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  std::cin >> n;
  std::vector<int> h(n + 1, 0);
  for (int i = 0; i < n; ++i) {
    std::cin >> h[i];
  }

  std::stack<int> indices;
  long long ans = 0;
  for (int i = 0; i <= n; ++i) {
    while (!indices.empty() && h[indices.top()] > h[i]) {
      int height = h[indices.top()];
      indices.pop();
      int l = indices.empty() ? 0 : indices.top() + 1;
      long long area = 1LL * height * (i - l);
      ans = std::max(ans, area);
    }
    indices.push(i);
  }

  std::cout << ans << '\n';
  return 0;
}
