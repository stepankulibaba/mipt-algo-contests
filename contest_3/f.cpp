#include <deque>
#include <iostream>
#include <string>

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  std::cin >> n;
  std::deque<int> q;
  std::deque<int> mins;
  for (int i = 0; i < n; ++i) {
    std::string cmd;
    std::cin >> cmd;
    if (cmd == "enqueue") {
      int x = 0;
      std::cin >> x;
      q.push_back(x);
      while (!mins.empty() && mins.back() > x) {
        mins.pop_back();
      }
      mins.push_back(x);
      std::cout << "ok\n";
    } else if (cmd == "size") {
      std::cout << q.size() << '\n';
    } else if (cmd == "clear") {
      q.clear();
      mins.clear();
      std::cout << "ok\n";
    } else if (q.empty()) {
      std::cout << "error\n";
    } else if (cmd == "min") {
      std::cout << mins.front() << '\n';
    } else {
      std::cout << q.front() << '\n';
      if (cmd == "dequeue") {
        if (mins.front() == q.front()) {
          mins.pop_front();
        }
        q.pop_front();
      }
    }
  }
  return 0;
}
