#include <iostream>
#include <string>
#include <vector>

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  std::cin >> n;
  std::vector<std::string> names(n);
  std::vector<int> left(n);
  std::vector<int> right(n);
  for (int i = 0; i < n; ++i) {
    std::cin >> names[i];
    left[i] = (i + n - 1) % n;
    right[i] = (i + 1) % n;
  }

  for (int i = 0; i < n - 3; ++i) {
    int child = 0;
    std::cin >> child;
    --child;

    int l = left[child];
    int r = right[child];
    std::cout << names[l] << ' ' << names[r] << '\n';
    right[l] = r;
    left[r] = l;
  }
  return 0;
}
