#include <deque>
#include <iostream>
#include <vector>

std::vector<int> AxisMax(const std::vector<int>& best,
                         const std::vector<int>& values, int len, int step,
                         int window) {
  int size = static_cast<int>(best.size());
  std::vector<int> result(size);
  for (int base = 0; base < size; ++base) {
    if ((base / step) % len != 0) {
      continue;
    }
    std::deque<int> q;
    for (int i = len - 1; i >= 0; --i) {
      while (!q.empty() && q.front() >= i + window) {
        q.pop_front();
      }
      int id = base + (i * step);
      while (!q.empty() &&
             values[best[base + (q.back() * step)]] <= values[best[id]]) {
        q.pop_back();
      }
      q.push_back(i);
      result[id] = best[base + (q.front() * step)];
    }
  }
  return result;
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  int m = 0;
  int k = 0;
  int a = 0;
  int b = 0;
  int c = 0;
  std::cin >> n >> m >> k >> a >> b >> c;
  int size = n * m * k;
  std::vector<int> values(size);
  std::vector<int> next(size);
  for (int i = 0; i < size; ++i) {
    std::cin >> values[i];
    next[i] = i;
  }

  next = AxisMax(next, values, k, 1, c);
  next = AxisMax(next, values, m, k, b);
  next = AxisMax(next, values, n, m * k, a);
  for (int i = size - 1; i >= 0; --i) {
    if (next[i] != i) {
      next[i] = next[next[i]];
    }
  }

  int q = 0;
  std::cin >> q;
  for (int i = 0; i < q; ++i) {
    int x = 0;
    int y = 0;
    int z = 0;
    std::cin >> x >> y >> z;
    int id = next[(((x * m) + y) * k) + z];
    std::cout << id / (m * k) << ' ' << (id / k) % m << ' ' << id % k << '\n';
  }
  return 0;
}
