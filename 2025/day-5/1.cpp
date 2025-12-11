#include <algorithm>
#include <iostream>
#include <fstream>
#include <string>
#include <vector>

int main(){
  std::ifstream inputStream("input.txt");
  std::string line;
  bool isRange = true;
  std::vector<std::pair<long long, long long>> ranges;
  std::vector<long long> ids;
  while(std::getline(inputStream, line)){
    if(line.empty()){
      isRange = false;
      continue;
    }
    if(isRange){
      int dashPos = line.find('-');
      long long low = std::stoll(line.substr(0, dashPos));
      long long high = std::stoll(line.substr(dashPos + 1));
      ranges.push_back({low, high});
    }else
      ids.push_back(std::stoll(line));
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
  int ans = 0;
  for(int i=0; i<ids.size(); ++i){
    for(int j=0; j<merged.size(); ++j){
      long long low = merged[j].first, high = merged[j].second;
      if(low > ids[i])
        break;
      if(low <= ids[i] && high >= ids[i]){
        ++ans;
        break;
      }
    }
  }
  std::cout << ans << std::endl;
  return 0;
}

