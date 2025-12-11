#include <iostream>
#include <fstream>
#include <vector>

int main(){
  std::ifstream inputStream("input.txt");
  std::string line;

  long long ans = 0;

  while(std::getline(inputStream, line)){
    std::vector<long long> prev(12, -1);
    int n = line.length();
    for(int i=0; i<n; ++i){
      std::vector<long long> curr = prev;
      int x = line[i] - '0';
      if(x > curr[0])
        curr[0] = x;
      for(int j=0; j<11 && j<i; ++j){
        long long takes = prev[j]*10 + x;
        if(takes > curr[j+1])
          curr[j+1] = takes;
      }
      prev = curr;
    }
    ans += prev[11];
  }
  std::cout << ans << std::endl;
}
