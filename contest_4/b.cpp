#include <iostream>
#include <string>
#include <vector>

const int cMaxRunner = 100'000;
const int cFinish = 42'195;
const int cPrecision = 10;

void Update(std::vector<int>& tree, int pos, int delta) {
  for (int i = pos; i <= cFinish; i = i | (i + 1)) {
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

double GetShare(const std::vector<int>& tree, int p, int runners) {
  if (p == 0) {
    return 0;
  }
  if (runners == 1) {
    return 1;
  }
  return static_cast<double>(GetPrefixSum(tree, p - 1)) / (runners - 1);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);
  std::cout << std::fixed;
  std::cout.precision(cPrecision);

  int q = 0;
  std::cin >> q;
  std::vector<int> dist(cMaxRunner + 1);
  std::vector<int> tree(cFinish + 1);
  int runners = 0;

  for (int query = 0; query < q; ++query) {
    std::string cmd;
    int id = 0;
    std::cin >> cmd >> id;
    if (cmd == "CHEER") {
      std::cout << GetShare(tree, dist[id], runners) << '\n';
      continue;
    }

    int p = 0;
    std::cin >> p;
    if (dist[id] == 0) {
      ++runners;
    } else {
      Update(tree, dist[id], -1);
    }
    dist[id] = p;
    Update(tree, p, 1);
  }
  return 0;
}
