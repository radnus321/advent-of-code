#include <fstream>
#include <iostream>
#include <string>

int main(int argc, char **argv) {
  std::ifstream in(argc > 1 ? argv[1] : "input.txt");
  std::string line, colors = "roygbv";
  std::getline(in, line);

  int freq[6] = {};
  for (char c : line)
    ++freq[colors.find(c)];

  long total = 0;
  int cur = 0;
  for (std::size_t i = 0; i < line.size(); ++i) {
    for (int k = 0; k < 6; ++k) {
      int next = (cur - k + 6) % 6;
      if (freq[next]) {
        --freq[next];
        total += 6 - k;
        cur = next;
        break;
      }
    }
  }

  std::cout << total << std::endl;
}
