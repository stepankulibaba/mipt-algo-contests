#include <iostream>
#include <vector>

struct Train {
  int mass = 0;
  int tail = 0;
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  std::cin >> n;
  std::vector<Train> trains(n + 1);
  long long total = 0;

  for (int i = 1; i <= n; ++i) {
    int train = 0;
    int wagon = 0;
    std::cin >> train >> wagon;
    if (wagon == 0) {
      int tail = trains[train].tail;
      trains[i] = trains[tail];
    } else {
      trains[i] = {trains[train].mass + wagon, train};
    }
    total += trains[i].mass;
  }

  std::cout << total << '\n';
  return 0;
}
