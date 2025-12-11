#include <algorithm>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>

int main(){
  std::ifstream inputStream("input.txt");
  std::string line;
  std::vector<std::pair<long long, long long>> ranges;
  std::vector<long long> ids;
  while(std::getline(inputStream, line)){
    if(line.empty()){
      break;
    }
    int dashPos = line.find('-');
    long long low = std::stoll(line.substr(0, dashPos));
    long long high = std::stoll(line.substr(dashPos + 1));
    ranges.push_back({low, high});
  }
  // need to merge intervals
  std::sort(ranges.begin(), ranges.end());
  int n = ranges.size();
  std::vector<std::pair<long long , long long>> merged;
  long long low = -1, high = -1;
  for(int i=0; i<n; ++i){
    if(low == -1 || high == -1){
      low = ranges[i].first;
      high = ranges[i].second;
    }
    if(ranges[i].first <= high){
      high = std::max(high, ranges[i].second);
    }else{
      merged.push_back({low, high});
      low = ranges[i].first;
      high = ranges[i].second;
    }
  }
  merged.push_back({low, high});

  long long ans = 0;
  for(int i=0; i<merged.size(); ++i)
    ans += merged[i].second - merged[i].first + 1;
  
  std::cout << ans << std::endl;
  return 0;
}

