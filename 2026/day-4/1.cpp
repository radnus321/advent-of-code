#include <fstream>
#include <iostream>
#include <string>

std::string colors = "roygbv";

bool matchString(std::string s1, std::string s2) {
  if (s1.length() != s2.length())
    return false;
  int n = s1.length();
  for (int i = 0; i < n; ++i) {
    if (s1[i] != '?' && s2[i] != '?' && s1[i] != s2[i])
      return false;
  }
  return true;
}

bool isValid(std::string &line, std::string match, int idx) {
  int m = match.length(), n = line.length();
  int quesPos = match.find('?');
  if (quesPos != std::string::npos) {
    for (char c : colors) {
      match[quesPos] = c;
      if(isValid(line, match, idx))
        return true;
    }
    return false;
  }
  if (idx + m >= n) {
    int matchLen = n - idx;
    if (matchString(match.substr(0, matchLen), line.substr(idx, matchLen)))
      return true;
    else
      return false;
  }
  return (matchString(match, line.substr(idx, m))) &&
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

std::string stripInitialQuestionMarks(std::string &s) {
  int i = 0;
  while (s[i] == '?')
    ++i;
  return s.substr(i, s.length() - i);
}

int main() {
  std::string line;
  std::ifstream inputStream("input.txt");

  int total = 0;

  while (std::getline(inputStream, line)) {
    std::string strippedLine = stripInitialQuestionMarks(line);
    if (strippedLine.length() == 0)
      total += 1;
    else
      total += getRequiredInstructions(strippedLine);
  }
  std::cout << total << std::endl;

  return 0;
}
