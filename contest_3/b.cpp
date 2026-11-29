#include <iostream>
#include <stack>
#include <string>

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  std::stack<int> numbers;
  std::string token;
  while (std::cin >> token) {
    if (token != "+" && token != "-" && token != "*") {
      numbers.push(std::stoi(token));
      continue;
    }

    int b = numbers.top();
    numbers.pop();
    int a = numbers.top();
    numbers.pop();

    if (token == "+") {
      numbers.push(a + b);
    } else if (token == "-") {
      numbers.push(a - b);
    } else {
      numbers.push(a * b);
    }
  }

  std::cout << numbers.top() << '\n';
  return 0;
}
