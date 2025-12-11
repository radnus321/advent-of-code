#include <ios>
#include <iostream>
#include <fstream>
#include <string>

long long process(std::string range){
    int splitPos = range.find('-');
    std::pair<std::string, long long> start = {range.substr(0, splitPos), std::stoll(range.substr(0, splitPos))};
    std::pair<std::string, long long> end = {range.substr(splitPos + 1), std::stoll(range.substr(splitPos + 1))};

    int startLength = start.first.length();
    int endLength = end.first.length();

    long long low = 0, high = 0;

    if(startLength >= 2)
      low = std::stoll(start.first.substr(0, startLength/2));

    if(endLength >= 2)
      high = std::stoll(end.first.substr(0, (endLength + 1)/2));

    long long sum = 0;

    for(long long i = low; i <= high; ++i){
      long long curr = std::stoll(std::to_string(i) + std::to_string(i));
      if(curr >= start.second && curr <= end.second){
        sum += curr;
      }
      if(curr > end.second)
        break;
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

