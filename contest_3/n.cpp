#include <iostream>
#include <map>
#include <set>
#include <utility>
#include <vector>

using Block = std::pair<long long, long long>;
using Blocks = std::map<long long, long long>;

void AddFree(Blocks& blocks, std::set<Block>& best, long long start,
             long long len) {
  if (len > 0) {
    blocks.emplace(start, len);
    best.emplace(-len, start);
  }
}

void RemoveFree(Blocks& blocks, std::set<Block>& best, long long start) {
  auto it = blocks.find(start);
  best.erase({-it->second, start});
  blocks.erase(it);
}

long long Allocate(Blocks& blocks, std::set<Block>& best, long long size) {
  if (best.empty() || -best.begin()->first < size) {
    return -1;
  }
  long long start = best.begin()->second;
  long long len = -best.begin()->first;
  RemoveFree(blocks, best, start);
  AddFree(blocks, best, start + size, len - size);
  return start;
}

void Release(Blocks& blocks, std::set<Block>& best, long long start,
             long long len) {
  auto right = blocks.lower_bound(start);
  if (right != blocks.end() && start + len == right->first) {
    len += right->second;
    RemoveFree(blocks, best, right->first);
  }

  auto left = blocks.lower_bound(start);
  if (left != blocks.begin()) {
    --left;
    if (left->first + left->second == start) {
      start = left->first;
      len += left->second;
      RemoveFree(blocks, best, start);
    }
  }
  AddFree(blocks, best, start, len);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  long long n = 0;
  int q = 0;
  std::cin >> n >> q;
  Blocks blocks;
  std::set<Block> best;
  std::vector<Block> used(q + 1);
  AddFree(blocks, best, 1, n);

  for (int id = 1; id <= q; ++id) {
    long long request = 0;
    std::cin >> request;
    if (request > 0) {
      long long start = Allocate(blocks, best, request);
      used[id] = {start, request};
      std::cout << start << '\n';
    } else {
      int index = static_cast<int>(-request);
      if (used[index].first > 0) {
        Release(blocks, best, used[index].first, used[index].second);
        used[index] = {0, 0};
      }
    }
  }
  return 0;
}
