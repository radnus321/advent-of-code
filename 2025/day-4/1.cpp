#include<iostream>
#include<fstream>

int main(){
  std::ifstream inputStream("input.txt");
  std::string prev, curr, next;

  std::getline(inputStream, prev);
  std::getline(inputStream, curr);

  int n = curr.length(), ans = 0;

  // for first line
  for(int i=0; i<n; ++i){
    int count = 0;
    if(prev[i] != '@')
      continue;
    if(i > 0)
      count += (prev[i-1] == '@' ? 1 : 0) + (curr[i-1] == '@' ? 1 : 0);
    count += (curr[i] == '@' ? 1 : 0);
    if(i < n-1)
      count += (prev[i+1] == '@' ? 1 : 0) + (curr[i+1] == '@' ? 1 : 0);
    if(count < 4){
      ++ans;
    }
  }

  while(std::getline(inputStream, next)){
    for(int i=0; i<curr.length(); ++i){
      if(curr[i] != '@')
        continue;
      int count = 0;
      if(i > 0)
        count += (prev[i-1] == '@' ? 1 : 0) + (curr[i-1] == '@' ? 1 : 0) + (next[i-1] == '@' ? 1 : 0);
      count += (prev[i] == '@' ? 1 : 0) + (next[i] == '@' ? 1 : 0);
      if(i < n-1)
        count += (prev[i+1] == '@' ? 1 : 0) + (curr[i+1] == '@' ? 1 : 0) + (next[i+1] == '@' ? 1 : 0);

      if(count < 4)
        ++ans;
    }
    // iterating
    prev = curr;
    curr = next;
  }
  
  // for last line
  for(int i=0; i<n; ++i){
    int count = 0;
    if(curr[i] != '@')
      continue;
    if(i > 0)
      count += (curr[i-1] == '@' ? 1 : 0) + (prev[i-1] == '@' ? 1 : 0);
    count += (prev[i] == '@' ? 1 : 0);
    if(i < n-1)
      count += (curr[i+1] == '@' ? 1 : 0) + (prev[i+1] == '@' ? 1 : 0);
    if(count < 4)
      ++ans;
  }
  std::cout << ans << std::endl;
  return 0;
}
