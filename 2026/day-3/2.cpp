#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

bool isValidAndIsTree(std::vector<std::string> &grid,
                      std::pair<int, int> &currPos) {
  int m = grid.size(), n = grid[0].size();
  return currPos.first >= 0 && currPos.second >= 0 && currPos.first < m &&
         currPos.second < n && grid[currPos.first][currPos.second] == '#';
}

int countSquares(std::vector<std::string> &grid, int i, int j) {
  int m = grid.size(), n = grid[0].size(), cnt = 0;
  int max_side_length = std::min(m, n);

  for (int k = 1; k < max_side_length; ++k) {
    for (int x = 1; x <= k; ++x) {
      int y = k - x;
      std::pair<int, int> currPos = {i, j};
      if (!isValidAndIsTree(grid, currPos))
        continue;
      currPos.first += x;
      currPos.second += y;
      if (!isValidAndIsTree(grid, currPos))
        continue;
      currPos.first -= y;
      currPos.second += x;
      if (!isValidAndIsTree(grid, currPos))
        continue;
      currPos.first -= x;
      currPos.second -= y;
      if (!isValidAndIsTree(grid, currPos))
        continue;
      ++cnt;
    }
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
