#include <iostream>
#include <fstream>
#include <sstream>
#include <stack>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
#include <locale>

inline void ltrim(std::string &s) {
    s.erase(s.begin(), std::find_if(s.begin(), s.end(), [](unsigned char ch) {
        return !std::isspace(ch);
    }));
}

inline void rtrim(std::string &s) {
    s.erase(std::find_if(s.rbegin(), s.rend(), [](unsigned char ch) {
        return !std::isspace(ch);
    }).base(), s.end());
}

std::vector<std::string> transpose(std::vector<std::string> &arr){
  std::vector<std::string> transposedArr;
  int n = arr.size(), m = arr[0].size();
  for(int j=0; j<m; ++j){
    std::string transposedRow;
    for(int i=0; i<n; ++i){
      transposedRow.push_back(arr[i][j]);
    }
    transposedArr.push_back(transposedRow);
  }
  return transposedArr;
}

int main(){
  std::ifstream inputStream("input.txt");
  std::string line;
  std::vector<std::string> arr;
  while(std::getline(inputStream, line)){
    arr.push_back(line);
  }
  for(int i=0; i<arr.size(); ++i){
    std::reverse(arr[i].begin(), arr[i].end());
  }
  std::vector<std::string> transposedArr = transpose(arr);

  std::stack<int> nums;
  char op = '.';
  long long ans = 0;
  for(int i=0; i<transposedArr.size(); ++i){
    std::string line = transposedArr[i];
    rtrim(line);
    ltrim(line);

    if(line.empty()){
      long long start = op == '+' ? 0 : 1;
      while(!nums.empty()){
        int x = nums.top();
        nums.pop();
        start = op == '+' ? start + x : start * x; 
      }
      ans += start;
      continue;
    }

    if(!std::isdigit(line.back())){
      op = line.back();
      line.pop_back();
    }
    nums.push(std::stoi(line));
  }

  long long start = op == '+' ? 0 : 1;
  while(!nums.empty()){
    int x = nums.top();
    nums.pop();
    start = op == '+' ? start + x : start * x; 
  }

  ans += start;
  std::cout << ans << std::endl;

  return 0;
}
