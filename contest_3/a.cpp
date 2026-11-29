#include <iostream>
#include <stack>
#include <string>

bool IsCorrect(const std::string& s) {
  std::stack<char> brackets;

  for (char ch : s) {
    if (ch == '(' || ch == '[' || ch == '{') {
      brackets.push(ch);
      continue;
    }

    if (brackets.empty()) {
      return false;
    }
    if ((ch == ')' && brackets.top() != '(') ||
        (ch == ']' && brackets.top() != '[') ||
        (ch == '}' && brackets.top() != '{')) {
      return false;
    }
    brackets.pop();
  }

  return brackets.empty();
}

int main() {
  std::string s;
  std::cin >> s;
  std::cout << (IsCorrect(s) ? "YES" : "NO") << '\n';
  return 0;
}
