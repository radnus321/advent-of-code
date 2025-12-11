#include<iostream>
#include<fstream>
#include <sstream>
#include <string>
#include <utility>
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

std::vector<std::vector<int>> transpose(std::vector<std::vector<int>> &arr){
  std::vector<std::vector<int>> transposedArr;
  int n = arr.size(), m = arr[0].size();
  for(int j=0; j<m; ++j){
    std::vector<int> transposedRow;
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
  std::vector<std::vector<int>> arr;
  std::vector<char> ops;
  while(std::getline(inputStream, line)){
    std::stringstream ss(line);
    std::vector<int> nums;
    char delimeter = ' ';
    std::string word;
    while(getline(ss, word, delimeter)){
      ltrim(word);
      rtrim(word);
      if(word == "")
        continue;
      try{
        int num = std::stoi(word);
        nums.push_back(num);
      }catch(...){
        ops.push_back(word[0]);
      }
    }
    if(!nums.empty())
      arr.push_back(nums);
  }

  std::vector<std::vector<int>> transposedArr = transpose(arr);
  long long ans = 0;
  for(int i=0; i<transposedArr.size(); ++i){
    char op = ops[i];
    long long start = op == '+' ? 0 : 1;
    for(int j=0; j<transposedArr[i].size(); ++j){
      start = op == '+' ? start + transposedArr[i][j] : start * transposedArr[i][j];
    }
    ans += start;
  }
  std::cout << ans << std::endl;
  return 0;
}
