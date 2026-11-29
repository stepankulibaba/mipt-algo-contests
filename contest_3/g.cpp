#include <deque>
#include <iostream>
#include <vector>

std::vector<int> WindowMin(const std::vector<int>& a, int k) {
  std::deque<int> q;
  std::vector<int> ans;
  int n = static_cast<int>(a.size());
  for (int i = 0; i < n; ++i) {
    while (!q.empty() && q.front() <= i - k) {
      q.pop_front();
    }
    while (!q.empty() && a[q.back()] >= a[i]) {
      q.pop_back();
    }
    q.push_back(i);
    if (i >= k - 1) {
      ans.push_back(a[q.front()]);
    }
  }
  return ans;
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  int k = 0;
  std::cin >> n >> k;
  int m = n - k + 1;
  std::vector<std::vector<int>> rows(n);
  for (int i = 0; i < n; ++i) {
    std::vector<int> row(n);
    for (int& value : row) {
      std::cin >> value;
    }
    rows[i] = WindowMin(row, k);
  }

  std::vector<std::vector<int>> ans(m, std::vector<int>(m));
  for (int j = 0; j < m; ++j) {
    std::vector<int> column(n);
    for (int i = 0; i < n; ++i) {
      column[i] = rows[i][j];
    }
    std::vector<int> mins = WindowMin(column, k);
    for (int i = 0; i < m; ++i) {
      ans[i][j] = mins[i];
    }
  }

  for (const std::vector<int>& row : ans) {
    for (int value : row) {
      std::cout << value << ' ';
    }
    std::cout << '\n';
  }
  return 0;
}
