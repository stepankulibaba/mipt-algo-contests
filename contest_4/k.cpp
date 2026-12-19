#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Point {
  int x = 0;
  int y = 0;
  int weight = 0;
};

struct Bucket {
  std::vector<int> ys;
  std::vector<long long> tree;
};

void Update(std::vector<long long>& tree, int pos, int delta) {
  int n = static_cast<int>(tree.size());
  for (int i = pos; i < n; i = i | (i + 1)) {
    tree[i] += delta;
  }
}

long long GetPrefixSum(const std::vector<long long>& tree, int r) {
  long long sum = 0;
  for (int i = r; i >= 0; i = (i & (i + 1)) - 1) {
    sum += tree[i];
  }
  return sum;
}

void AddWeight(std::vector<Bucket>& buckets, const Point& point, int delta) {
  int n = static_cast<int>(buckets.size());
  for (int i = point.x; i < n; i = i | (i + 1)) {
    Bucket& bucket = buckets[i];
    int pos = static_cast<int>(
        std::lower_bound(bucket.ys.begin(), bucket.ys.end(), point.y) -
        bucket.ys.begin());
    Update(bucket.tree, pos, delta);
  }
}

long long GetSum(const std::vector<Bucket>& buckets, int x, int y) {
  long long sum = 0;
  for (int i = x; i >= 0; i = (i & (i + 1)) - 1) {
    const Bucket& bucket = buckets[i];
    int count = static_cast<int>(
        std::upper_bound(bucket.ys.begin(), bucket.ys.end(), y) -
        bucket.ys.begin());
    sum += GetPrefixSum(bucket.tree, count - 1);
  }
  return sum;
}

void SortUnique(std::vector<int>& coords) {
  std::sort(coords.begin(), coords.end());
  coords.erase(std::unique(coords.begin(), coords.end()), coords.end());
}

std::vector<Bucket> Build(std::vector<Point>& points,
                          const std::vector<int>& xs) {
  std::vector<Bucket> buckets(xs.size());
  int n = static_cast<int>(xs.size());
  for (Point& point : points) {
    point.x = static_cast<int>(std::lower_bound(xs.begin(), xs.end(), point.x) -
                               xs.begin());
    for (int i = point.x; i < n; i = i | (i + 1)) {
      buckets[i].ys.push_back(point.y);
    }
  }
  for (Bucket& bucket : buckets) {
    SortUnique(bucket.ys);
    bucket.tree.resize(bucket.ys.size());
  }
  for (const Point& point : points) {
    AddWeight(buckets, point, point.weight);
  }
  return buckets;
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  std::cin >> n;
  std::vector<Point> points(n);
  std::vector<int> xs;
  xs.reserve(n);
  for (Point& point : points) {
    std::cin >> point.x >> point.y >> point.weight;
    xs.push_back(point.x);
  }
  SortUnique(xs);
  std::vector<Bucket> buckets = Build(points, xs);

  int q = 0;
  std::cin >> q;
  for (int query = 0; query < q; ++query) {
    std::string cmd;
    int a = 0;
    int b = 0;
    std::cin >> cmd >> a >> b;
    if (cmd == "change") {
      Point& point = points[a - 1];
      AddWeight(buckets, point, b - point.weight);
      point.weight = b;
    } else {
      int count = static_cast<int>(std::upper_bound(xs.begin(), xs.end(), a) -
                                   xs.begin());
      std::cout << GetSum(buckets, count - 1, b) << '\n';
    }
  }
  return 0;
}
