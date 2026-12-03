#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int countSquares(std::vector<std::string> &grid, int i, int j) {
  int m = grid.size(), n = grid[0].size(), cnt = 0;
  int max_side_length = std::min(m, n);

  for (int k = 1; k < max_side_length; ++k) {
    if (grid[i][j] != '#')
      continue;
    else if (i + k >= m || j + k >= n)
      continue;
    else if (grid[i + k][j] != '#' || grid[i][j + k] != '#' ||
             grid[i + k][j + k] != '#')
      continue;
    else
      ++cnt;
  }
  return cnt;
}

int main() {
  std::string line;
  std::ifstream inputStream("input.txt");
  std::vector<std::string> grid = std::vector<std::string>();

  while (std::getline(inputStream, line)) {
    grid.push_back(line);
  }

  int m = grid.size(), total = 0;

  for (int i = 0; i < grid.size(); ++i) {
    for (int j = 0; j < grid[0].size(); ++j) {
      total += countSquares(grid, i, j);
    }
  }

  std::cout << total << std::endl;

  return 0;
}
