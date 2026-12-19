#include <iostream>
#include <string>
#include <vector>

void SwapNodes(std::vector<int>& heap, std::vector<int>& pos, int i, int j) {
  int temp = heap[i];
  heap[i] = heap[j];
  heap[j] = temp;
  pos[heap[i]] = i;
  pos[heap[j]] = j;
}

void SiftUp(std::vector<int>& heap, std::vector<int>& pos,
            const std::vector<long long>& key, int i) {
  while (i > 0) {
    int parent = (i - 1) / 2;
    if (key[heap[parent]] <= key[heap[i]]) {
      break;
    }
    SwapNodes(heap, pos, i, parent);
    i = parent;
  }
}

void SiftDown(std::vector<int>& heap, std::vector<int>& pos,
              const std::vector<long long>& key, int i) {
  int n = static_cast<int>(heap.size());
  while ((2 * i) + 1 < n) {
    int child = (2 * i) + 1;
    if (child + 1 < n && key[heap[child + 1]] < key[heap[child]]) {
      ++child;
    }
    if (key[heap[i]] <= key[heap[child]]) {
      break;
    }
    SwapNodes(heap, pos, i, child);
    i = child;
  }
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int q = 0;
  std::cin >> q;
  std::vector<int> heap;
  std::vector<int> pos(q + 1, -1);
  std::vector<long long> key(q + 1);

  for (int id = 1; id <= q; ++id) {
    std::string cmd;
    std::cin >> cmd;
    if (cmd == "insert") {
      std::cin >> key[id];
      pos[id] = static_cast<int>(heap.size());
      heap.push_back(id);
      SiftUp(heap, pos, key, pos[id]);
    } else if (cmd == "getMin") {
      std::cout << key[heap[0]] << '\n';
    } else if (cmd == "extractMin") {
      int last = static_cast<int>(heap.size()) - 1;
      SwapNodes(heap, pos, 0, last);
      pos[heap.back()] = -1;
      heap.pop_back();
      SiftDown(heap, pos, key, 0);
    } else if (cmd == "decreaseKey") {
      int index = 0;
      long long delta = 0;
      std::cin >> index >> delta;
      key[index] -= delta;
      SiftUp(heap, pos, key, pos[index]);
    }
  }
  return 0;
}
