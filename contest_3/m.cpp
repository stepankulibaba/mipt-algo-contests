#include <iostream>
#include <vector>

const int cLevels = 21;

struct Node {
  int value = 0;
  int id = 0;
  int parent = 0;
  int child = 0;
  int next = 0;
  int degree = 0;
  int heap = 0;
};

bool Better(const std::vector<Node>& nodes, int first, int second) {
  if (nodes[first].value != nodes[second].value) {
    return nodes[first].value < nodes[second].value;
  }
  return nodes[first].id < nodes[second].id;
}

void AddTree(std::vector<Node>& nodes, std::vector<std::vector<int>>& roots,
             int heap, int root) {
  int degree = nodes[root].degree;
  while (roots[heap][degree] != 0) {
    int other = roots[heap][degree];
    roots[heap][degree] = 0;
    if (Better(nodes, other, root)) {
      int temp = root;
      root = other;
      other = temp;
    }
    nodes[other].parent = root;
    nodes[other].next = nodes[root].child;
    nodes[root].child = other;
    ++nodes[root].degree;
    ++degree;
  }
  nodes[root].heap = heap;
  roots[heap][degree] = root;
}

void SwapItems(std::vector<Node>& nodes, std::vector<int>& pos, int first,
               int second) {
  int value = nodes[first].value;
  int id = nodes[first].id;
  nodes[first].value = nodes[second].value;
  nodes[first].id = nodes[second].id;
  nodes[second].value = value;
  nodes[second].id = id;
  pos[nodes[first].id] = first;
  pos[nodes[second].id] = second;
}

void UpdateMin(const std::vector<Node>& nodes,
               const std::vector<std::vector<int>>& roots,
               std::vector<int>& minimum, int heap) {
  minimum[heap] = 0;
  for (int root : roots[heap]) {
    if (root != 0 &&
        (minimum[heap] == 0 || Better(nodes, root, minimum[heap]))) {
      minimum[heap] = root;
    }
  }
}

void Merge(std::vector<Node>& nodes, std::vector<std::vector<int>>& roots,
           std::vector<int>& minimum, int from, int to) {
  if (from == to) {
    return;
  }
  for (int degree = 0; degree < cLevels; ++degree) {
    int root = roots[from][degree];
    roots[from][degree] = 0;
    if (root != 0) {
      AddTree(nodes, roots, to, root);
    }
  }
  minimum[from] = 0;
  UpdateMin(nodes, roots, minimum, to);
}

int Erase(std::vector<Node>& nodes, std::vector<int>& pos,
          std::vector<std::vector<int>>& roots, std::vector<int>& minimum,
          int id) {
  int root = pos[id];
  if (root == 0) {
    return 0;
  }
  while (nodes[root].parent != 0) {
    int parent = nodes[root].parent;
    SwapItems(nodes, pos, root, parent);
    root = parent;
  }

  int heap = nodes[root].heap;
  roots[heap][nodes[root].degree] = 0;
  int child = nodes[root].child;
  while (child != 0) {
    int next = nodes[child].next;
    nodes[child].parent = 0;
    nodes[child].next = 0;
    AddTree(nodes, roots, heap, child);
    child = next;
  }
  nodes[root].child = 0;
  nodes[root].degree = 0;
  pos[id] = 0;
  UpdateMin(nodes, roots, minimum, heap);
  return root;
}

void Change(std::vector<Node>& nodes, std::vector<int>& pos,
            std::vector<std::vector<int>>& roots, std::vector<int>& minimum,
            int id, int value) {
  int root = Erase(nodes, pos, roots, minimum, id);
  int heap = nodes[root].heap;
  nodes[root].value = value;
  pos[id] = root;
  AddTree(nodes, roots, heap, root);
  UpdateMin(nodes, roots, minimum, heap);
}

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n = 0;
  int q = 0;
  std::cin >> n >> q;
  std::vector<Node> nodes(q + 1);
  std::vector<int> pos(q + 1);
  std::vector<std::vector<int>> roots(n + 1, std::vector<int>(cLevels));
  std::vector<int> minimum(n + 1);
  int count = 0;
  for (int i = 0; i < q; ++i) {
    int cmd = 0;
    int a = 0;
    std::cin >> cmd >> a;
    if (cmd == 0) {
      int x = 0;
      std::cin >> x;
      ++count;
      nodes[count].value = x;
      nodes[count].id = count;
      pos[count] = count;
      AddTree(nodes, roots, a, count);
      UpdateMin(nodes, roots, minimum, a);
    } else if (cmd == 1) {
      int b = 0;
      std::cin >> b;
      Merge(nodes, roots, minimum, a, b);
    } else if (cmd == 2) {
      Erase(nodes, pos, roots, minimum, a);
    } else if (cmd == 3) {
      int x = 0;
      std::cin >> x;
      Change(nodes, pos, roots, minimum, a, x);
    } else if (cmd == 4) {
      std::cout << nodes[minimum[a]].value << '\n';
    } else if (cmd == 5) {
      Erase(nodes, pos, roots, minimum, nodes[minimum[a]].id);
    }
  }
  return 0;
}
