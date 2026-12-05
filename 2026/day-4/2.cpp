#include <fstream>
#include <iostream>
#include <string>

bool matchStringAndQuestionMark(std::string &s1, int idx1,
                                const std::string &s2, int idx2, int len) {
  for (int i = 0; i < len; ++i) {
    char &c1 = s1[idx1 + i];
    char c2 = s2[idx2 + i];
    if (c2 == '?')
      continue;
    if (c1 == '?')
      c1 = c2;
    else if (c1 != c2)
      return false;
  }
  return true;
}

bool isValid(const std::string &line, std::string &match, int idx) {
  int m = match.length(), n = line.length();
  if (idx + m >= n) {
    int matchLen = n - idx;
    if (matchStringAndQuestionMark(match, 0, line, idx, matchLen))
      return true;
    else
      return false;
  }
  return (matchStringAndQuestionMark(match, 0, line, idx, m)) &&
         isValid(line, match, idx + m);
}

int getRequiredInstructions(std::string &line) {
  int n = line.length();
  for (int i = 1; i <= n; ++i) {
    std::string match = line.substr(0, i);
    if (isValid(line, match, 0))
      return i;
  }
  return line.length();
}

int main() {
  std::string line;
  std::ifstream inputStream("input.txt");

  std::string finalLine = "";

  while (std::getline(inputStream, line)) {
    finalLine.append(line);
  }
  std::cout << getRequiredInstructions(finalLine) << std::endl;

  return 0;
}
