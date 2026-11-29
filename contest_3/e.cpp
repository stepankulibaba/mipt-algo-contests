#include <deque>
#include <iostream>

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  std::cin >> n;
  std::deque<int> left;
  std::deque<int> right;
  for (int i = 0; i < n; ++i) {
    char cmd = 0;
    std::cin >> cmd;
    if (cmd == '-') {
      std::cout << left.front() << '\n';
      left.pop_front();
    } else {
      int x = 0;
      std::cin >> x;
      if (cmd == '+') {
        right.push_back(x);
      } else {
        right.push_front(x);
      }
    }

    if (left.size() < right.size()) {
      left.push_back(right.front());
      right.pop_front();
    } else if (left.size() > right.size() + 1) {
      right.push_front(left.back());
      left.pop_back();
    }
  }
  return 0;
}
