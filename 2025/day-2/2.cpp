#include <ios>
#include <iostream>
#include <fstream>
#include <string>
#include <unordered_set>

long long process(std::string range){
    int splitPos = range.find('-');
    std::pair<std::string, long long> start = {range.substr(0, splitPos), std::stoll(range.substr(0, splitPos))};
    std::pair<std::string, long long> end = {range.substr(splitPos + 1), std::stoll(range.substr(splitPos + 1))};

    int startLength = start.first.length();
    int endLength = end.first.length();

    long long sum = 0;
    std::unordered_set<long long> idsFound;

    int repeatTimes = 2;
    while(repeatTimes <= endLength){
      long long low = 0, high = 0;
      if(startLength >= repeatTimes)
        low = std::stoll(start.first.substr(0, startLength/repeatTimes));

      if(endLength >= repeatTimes)
        high = std::stoll(end.first.substr(0, (endLength + repeatTimes - 1)/repeatTimes));

      std::cout << "repeating: " << repeatTimes << " times " << " low: " << low << " high: " << high << std::endl;
      for(long long i = low; i <= high; ++i){
        std::string currString = "";
        for(int j=0; j<repeatTimes; ++j){
          currString += std::to_string(i);
        }
        long long curr = std::stoll(currString);
        if(curr >= start.second && curr <= end.second){
          if(idsFound.find(curr) == idsFound.end()){
            std::cout << "found: " << curr << std::endl;
            idsFound.insert(curr);
            sum += curr;
          }
        }
        if(curr > end.second)
          break;
      }
      ++repeatTimes;
    }
    return sum;
}

int main(){
  std::ifstream inputStream("input.txt");
  char ch;
  std::string range = "", last = "";

  long long ans = 0;

  while(inputStream >> std::noskipws >> ch){
    if(ch != ','){
      range.push_back(ch);
    }
    else{
      last = range;
      std::cout << "range: " << range << std::endl;
      ans += process(range);
      range = "";
    }
  }
  // because the file does not end with a comma, last entry is not being processed
  ans += process(range);
  std::cout << ans << std::endl;
}
