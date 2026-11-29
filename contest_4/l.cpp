#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

struct Query {
  int type = 0;
  int x1 = 0;
  int y1 = 0;
  int x2 = 0;
  int y2 = 0;
};

void Update(std::vector<int>& tree, int pos, int delta) {
  int n = static_cast<int>(tree.size());
  for (int i = pos; i < n; i = i | (i + 1)) {
    tree[i] += delta;
  }
}

int GetPrefixSum(const std::vector<int>& tree, int r) {
  int sum = 0;
  for (int i = r; i >= 0; i = (i & (i + 1)) - 1) {
    sum += tree[i];
  }
  return sum;
}

void SortUnique(std::vector<int>& coords) {
  std::sort(coords.begin(), coords.end());
  coords.erase(std::unique(coords.begin(), coords.end()), coords.end());
}

void AddInterval(std::vector<int>& tree, const std::vector<int>& coords, int l,
                 int r) {
  int first = static_cast<int>(
      std::lower_bound(coords.begin(), coords.end(), l) - coords.begin());
  int last = static_cast<int>(
      std::lower_bound(coords.begin(), coords.end(), r) - coords.begin());
  Update(tree, first, 1);
  Update(tree, last, -1);
}

int CountAt(const std::vector<int>& tree, const std::vector<int>& coords,
            int pos) {
  int count = static_cast<int>(
      std::upper_bound(coords.begin(), coords.end(), pos) - coords.begin());
  return GetPrefixSum(tree, count - 1);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int h = 0;
  int w = 0;
  int n = 0;
  int q = 0;
  std::cin >> h >> w >> n >> q;
  std::vector<std::pair<int, int>> ones(n);
  for (auto& cell : ones) {
    std::cin >> cell.first >> cell.second;
  }
  std::sort(ones.begin(), ones.end());

  std::vector<Query> queries(q);
  std::vector<int> xs;
  std::vector<int> ys;
  for (Query& query : queries) {
    std::cin >> query.type >> query.x1 >> query.y1;
    if (query.type == 1) {
      std::cin >> query.x2 >> query.y2;
      xs.push_back(query.x1 + 1);
      xs.push_back(query.x2 + 1);
      ys.push_back(query.y1 + 1);
      ys.push_back(query.y2 + 1);
    }
  }
  SortUnique(xs);
  SortUnique(ys);
  std::vector<int> rows(xs.size());
  std::vector<int> cols(ys.size());
  int flips = 0;
  for (const Query& query : queries) {
    if (query.type == 1) {
      ++flips;
      AddInterval(rows, xs, query.x1 + 1, query.x2 + 1);
      AddInterval(cols, ys, query.y1 + 1, query.y2 + 1);
      continue;
    }
    std::pair<int, int> cell = {query.x1, query.y1};
    bool initial = std::binary_search(ones.begin(), ones.end(), cell);
    int changes =
        flips - CountAt(rows, xs, query.x1) - CountAt(cols, ys, query.y1);
    if (initial != (changes % 2 != 0)) {
      std::cout << "YES\n";
    } else {
      std::cout << "NO\n";
    }
  }
  return 0;
}
