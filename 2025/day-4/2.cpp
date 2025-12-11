#include<iostream>
#include<fstream>
#include <stack>
#include <string>
#include <vector>

int main(){
  std::ifstream inputStream("input.txt");
  std::string line;
  std::vector<std::string> arr;
  while(std::getline(inputStream, line)){
    arr.push_back(line);
  }
  int dir[8][2] = {{1, 0}, {-1, 0}, {0, 1}, {0, -1}, {1, 1}, {1, -1}, {-1, 1}, {-1, -1}};
  int ans = 0;
  while(true){
    int n = arr[0].length();
    int total = 0;
    std::stack<std::pair<int, int>> removable;
    for(int i=0; i<arr.size(); ++i){
      for(int j=0; j<n; ++j){
        int count = 0;
        if(arr[i][j] != '@')
          continue;
        for(auto& [dx, dy] : dir){
          int ni = i + dx, nj = j + dy;
          if(ni >= 0 && ni < arr.size() && nj >= 0 && nj < n && arr[ni][nj] == '@'){
            ++count;
          }
        }
        if(count < 4){
          removable.push({i, j});
          ++total;
        }
      }
    }
    while(!removable.empty()){
      auto &[x, y] = removable.top();
      removable.pop();
      arr[x][y] = '.';
    }
    ans += total;
    std::cout << "Removed: " << total << std::endl;
    if(!total)
      break;
  }
  std::cout << ans << std::endl;
  return 0;
}
