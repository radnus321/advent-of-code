#include<iostream>
#include<fstream>

int main(){
  std::ifstream inputStream("test.txt");


  std::string currLine;
  std::getline(inputStream, currLine);

  int n = currLine.length();
  std::string nextLine;

  long long ans = 0;
  int parity = true; // skipping alternative lines
  while(std::getline(inputStream, nextLine)){
    if(parity){
      parity = false;
      continue;
    }else
      parity = true;
    std::string newLine = currLine;
    for(int i=0; i<n; ++i){
      if(currLine[i] == 'S' && nextLine[i] == '^'){
        newLine[i-1] = 'S';
        newLine[i+1] = 'S';
        newLine[i] = '.';
        ++ans;
      }
    }
    currLine = newLine;
  }
  std::cout << ans << std::endl;
  return 0;
}
