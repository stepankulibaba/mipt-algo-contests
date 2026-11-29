#include <iostream>
#include <vector>

const int cClear = 6;

bool Better(int a, int b, bool is_min) { return is_min ? a < b : a > b; }

void SwapNodes(std::vector<int>& heap, std::vector<int>& pos, int i, int j) {
  int temp = heap[i];
  heap[i] = heap[j];
  heap[j] = temp;
  pos[heap[i]] = i;
  pos[heap[j]] = j;
}

void SiftUp(std::vector<int>& heap, std::vector<int>& pos,
            const std::vector<int>& values, int i, bool is_min) {
  while (i > 0) {
    int parent = (i - 1) / 2;
    if (!Better(values[heap[i]], values[heap[parent]], is_min)) {
      break;
    }
    SwapNodes(heap, pos, i, parent);
    i = parent;
  }
}

void SiftDown(std::vector<int>& heap, std::vector<int>& pos,
              const std::vector<int>& values, int i, bool is_min) {
  int n = static_cast<int>(heap.size());
  while ((2 * i) + 1 < n) {
    int child = (2 * i) + 1;
    if (child + 1 < n &&
        Better(values[heap[child + 1]], values[heap[child]], is_min)) {
      ++child;
    }
    if (!Better(values[heap[child]], values[heap[i]], is_min)) {
      break;
    }
    SwapNodes(heap, pos, i, child);
    i = child;
  }
}

void Erase(std::vector<int>& heap, std::vector<int>& pos,
           const std::vector<int>& values, int id, bool is_min) {
  int i = pos[id];
  int last = static_cast<int>(heap.size()) - 1;
  SwapNodes(heap, pos, i, last);
  heap.pop_back();
  pos[id] = -1;

  if (i < static_cast<int>(heap.size())) {
    int moved = heap[i];
    SiftUp(heap, pos, values, i, is_min);
    SiftDown(heap, pos, values, pos[moved], is_min);
  }
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int q = 0;
  std::cin >> q;
  std::vector<int> values(q);
  std::vector<int> min_heap;
  std::vector<int> max_heap;
  std::vector<int> min_pos(q);
  std::vector<int> max_pos(q);

  for (int id = 0; id < q; ++id) {
    int cmd = 0;
    std::cin >> cmd;
    if (cmd == 0) {
      std::cin >> values[id];
      min_pos[id] = static_cast<int>(min_heap.size());
      max_pos[id] = static_cast<int>(max_heap.size());
      min_heap.push_back(id);
      max_heap.push_back(id);
      SiftUp(min_heap, min_pos, values, min_pos[id], true);
      SiftUp(max_heap, max_pos, values, max_pos[id], false);
      std::cout << "ok\n";
    } else if (cmd == 5) {
      std::cout << min_heap.size() << '\n';
    } else if (cmd == cClear) {
      min_heap.clear();
      max_heap.clear();
      std::cout << "ok\n";
    } else if (min_heap.empty()) {
      std::cout << "error\n";
    } else {
      int item = cmd <= 2 ? min_heap[0] : max_heap[0];
      std::cout << values[item] << '\n';
      if (cmd == 1 || cmd == 3) {
        Erase(min_heap, min_pos, values, item, true);
        Erase(max_heap, max_pos, values, item, false);
      }
    }
  }
  return 0;
}
