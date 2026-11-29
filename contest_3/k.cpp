#include <algorithm>
#include <iostream>
#include <vector>

const int cBits = 30;
const long long cMod = 1LL << cBits;

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  int k = 0;
  long long a = 0;
  long long x = 0;
  long long y = 0;
  std::cin >> n >> k >> a >> x >> y;

  std::vector<int> best;
  best.reserve(k);
  for (int i = 0; i < n; ++i) {
    a = ((x * a) + y) % cMod;
    if (static_cast<int>(best.size()) < k) {
      best.push_back(static_cast<int>(a));
    } else if (a < best.front()) {
      std::pop_heap(best.begin(), best.end());
      best.back() = static_cast<int>(a);
    } else {
      continue;
    }
    std::push_heap(best.begin(), best.end());
  }

  std::sort(best.begin(), best.end());
  for (int value : best) {
    std::cout << value << ' ';
  }
  std::cout << '\n';
  return 0;
}
