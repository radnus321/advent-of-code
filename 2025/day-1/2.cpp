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

    count += increment / 100;


    int nextPos = (pos + direction * increment) % 100;
    nextPos = nextPos < 0 ? 100 + nextPos : nextPos;

    std::cout << "curr: " << pos << std::endl;
    std::cout << "increment: " << direction * increment << std::endl;
    std::cout << "next: " << nextPos << std::endl;

    // if current position is not 0 then
    // if next position is 0 add 1
    // else if positive direction and next position < current position add 1
    // else if negative direction and next position > current position add 1
      if(pos != 0 && (nextPos == 0 || (direction == 1 && nextPos < pos) || (direction == -1 && nextPos > pos)))
        count += 1;
    pos = nextPos;
  }
  std::cout << count << std::endl;
  return 0;
}
