#include <algorithm>
#include <cstdlib>
#include<iostream>
#include<fstream>
#include <string>
#include <vector>
#include <map>

int main(){
  std::ifstream inputStream("input.txt");
  std::string line;

  std::vector<std::pair<int, int>> arr;

  std::map<int, std::pair<int, int>> rowMap;
  while(std::getline(inputStream, line)){
    size_t commaPos = line.find(',');
    int x = std::stoi(line.substr(0, commaPos));
    int y = std::stoi(line.substr(commaPos + 1));
    if(rowMap.find(y) == rowMap.end()){
      rowMap[y] = {x, x};
    }else{
      if(rowMap[y].first > x)
        rowMap[y].first = x;
      if(rowMap[y].second < x)
        rowMap[y].second = x;
    }
  }

  long long maxArea = -1;
  for(auto &firstIt : rowMap){
    for(auto &secondIt : rowMap){
      if(firstIt.first <= secondIt.first)
        continue;
      maxArea = std::max(maxArea, (long long)(firstIt.first - secondIt.first + 1) * (long long)(firstIt.second.second - secondIt.second.first + 1));
      maxArea = std::max(maxArea, (long long)(firstIt.first - secondIt.first + 1) * (long long)(secondIt.second.second - firstIt.second.first + 1));
    }
  }

  std::cout << maxArea << std::endl;
  return 0;

}

