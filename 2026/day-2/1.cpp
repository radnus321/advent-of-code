#include <fstream>
#include <iostream>
#include <string>

int main() {
  std::string line, colors = "roygbv";
  std::ifstream inputStream("input.txt");

  std::getline(inputStream, line);
  int total = 0, curr = 0;

  for (char c : line) {
    int next = colors[c];
    total += next - curr + (next <= curr ? 6 : 0);
    curr = next;
  }

  std::cout << total << std::endl;
  return 0;
}
