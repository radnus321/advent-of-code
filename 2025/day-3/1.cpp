#include <iostream>
#include <fstream>
#include <string>

int main(){
  std::ifstream inputStream("input.txt");
  std::string line;

  long long ans = 0;

  while(std::getline(inputStream, line)){
    int largest = -1, largestPos = -1, nextLargest = -1;
    for(int i=0; i<line.length(); ++i){
      int x = line[i] - '0';
      if(largest < x){
        largest = x;
        largestPos = i;
      }
    }

    std::string newLine;
    if(largestPos == line.length() - 1){
      newLine = line.substr(0, line.length() - 1);
    }else{
      newLine = line.substr(largestPos + 1);
    }

    for(char ch : newLine){
      nextLargest = std::max(nextLargest, (ch - '0'));
    }

    if(largestPos == line.length() - 1){
      ans += nextLargest * 10 + largest;
    }else{
      ans += largest * 10 + nextLargest; 
    }
  }
  std::cout << ans << std::endl;
  return 0;
}

