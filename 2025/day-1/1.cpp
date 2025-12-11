#include <iostream>
#include <fstream>
#include <string>

int main(){
  std::string line;
  std::ifstream inputStream("input.txt");

  int pos = 50;
  int count = 0;

  while(std::getline(inputStream, line)){
    int direction = line[0] == 'L' ? -1 : 1;
    int increment = std::stoi(line.substr(1));
    pos = (pos + direction * increment) % 100;
    if(pos == 0)
      ++count;
  }
  std::cout << count << std::endl;
  return 0;
}

