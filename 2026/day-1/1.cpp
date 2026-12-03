#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <algorithm>
#include <functional>

int main(){
  std::string line;
  std::ifstream inputStream("input.txt");

  int pos = 50;
  int count = 0;

  std::unordered_map<int, int> mp;
  std::vector<std::pair<int, int>> sorted;

  while(std::getline(inputStream, line)){
    int x = std::stoi(line);
    if(mp.find(x) == mp.end())
      mp.insert({x, 1});
    else
      ++mp[x];
  }

  for(const auto &[num, cnt] : mp){
    sorted.push_back({cnt, num});
  }
  std::sort(sorted.begin(), sorted.end(), std::greater<>());
  std::cout << sorted[0].second * sorted[1].second * sorted[2].second << std::endl;
  return 0;
}

