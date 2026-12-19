#include <algorithm>
#include <iostream>
#include <vector>

struct Event {
  int x;
  int low;
  int high;
  int delta;
};

struct Node {
  int count = 0;
  int length = 0;
};

void Update(std::vector<Node>& tree, const std::vector<int>& ys,
            const Event& event, int node, int l, int r) {
  if (event.high <= l || r <= event.low) {
    return;
  }
  int left = 2 * node;
  int right = left + 1;
  if (event.low <= l && r <= event.high) {
    tree[node].count += event.delta;
  } else {
    int mid = l + ((r - l) / 2);
    Update(tree, ys, event, left, l, mid);
    Update(tree, ys, event, right, mid, r);
  }

  if (tree[node].count > 0) {
    tree[node].length = ys[r] - ys[l];
  } else if (r - l == 1) {
    tree[node].length = 0;
  } else {
    tree[node].length = tree[left].length + tree[right].length;
  }
}

long long GetArea(std::vector<Event>& events, std::vector<int>& ys) {
  if (events.empty()) {
    return 0;
  }
  std::sort(ys.begin(), ys.end());
  ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
  std::sort(events.begin(), events.end(),
            [](const Event& a, const Event& b) { return a.x < b.x; });

  std::vector<Node> tree(4 * ys.size());
  int last = static_cast<int>(ys.size()) - 1;
  int prev_x = events.front().x;
  long long area = 0;
  for (Event& event : events) {
    area += 1LL * (event.x - prev_x) * tree[1].length;
    prev_x = event.x;
    event.low = static_cast<int>(
        std::lower_bound(ys.begin(), ys.end(), event.low) - ys.begin());
    event.high = static_cast<int>(
        std::lower_bound(ys.begin(), ys.end(), event.high) - ys.begin());
    Update(tree, ys, event, 1, 0, last);
  }
  return area;
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  std::cin >> n;
  std::vector<Event> events;
  events.reserve(2 * n);
  std::vector<int> ys;
  ys.reserve(2 * n);
  for (int i = 0; i < n; ++i) {
    int x1 = 0;
    int y1 = 0;
    int x2 = 0;
    int y2 = 0;
    std::cin >> x1 >> y1 >> x2 >> y2;
    if (x1 == x2 || y1 == y2) {
      continue;
    }
    events.push_back({x1, y1, y2, 1});
    events.push_back({x2, y1, y2, -1});
    ys.push_back(y1);
    ys.push_back(y2);
  }
  std::cout << GetArea(events, ys) << '\n';
  return 0;
}
