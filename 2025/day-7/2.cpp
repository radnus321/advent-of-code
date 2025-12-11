#include<iostream>
#include<fstream>
#include <vector>

int main(){
  std::ifstream inputStream("input.txt");


  std::string currLine;
  std::getline(inputStream, currLine);

  int n = currLine.length();
  std::string nextLine;

  int parity = true; // skipping alternative lines

  std::vector<long long> prev(n, 0);
  for(int i=0; i<n; ++i)
    if(currLine[i] == 'S')
      prev[i] = 1;

  while(std::getline(inputStream, nextLine)){
    if(parity){
      parity = false;
      continue;
    }else
      parity = true;

    std::string newLine = currLine;
    std::vector<long long> curr = prev;

    for(int i=0; i<n; ++i){
      if(currLine[i] == 'S' && nextLine[i] == '^'){
        newLine[i-1] = 'S';
        newLine[i+1] = 'S';
        newLine[i] = '.';

        curr[i-1] += prev[i];
        curr[i+1] += prev[i];
        curr[i] = 0;
      }
    }
    currLine = newLine;
    prev = curr;
  }

  long long ans = 0;
  for(int i=0; i<n; ++i)
    ans += prev[i];
  std::cout << ans << std::endl;

  return 0;
}
