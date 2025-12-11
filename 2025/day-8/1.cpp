#include<algorithm>
#include <cmath>
#include <cstdlib>
#include <functional>
#include<iostream>
#include<fstream>
#include <sstream>
#include <string>
#include <vector>

bool sortDis(std::pair<std::pair<int, int>, long double> a, std::pair<std::pair<int, int>, long double> b){
  return a.second < b.second;
}

void dfs(int u, std::vector<bool> &vis, std::vector<std::vector<int>> &g, int &count){
  vis[u] = true;
  ++count;
  for(auto v : g[u]){
    if(!vis[v])
      dfs(v, vis, g, count);
  }
}

int main(){

  std::fstream inputStream("input.txt");
  std::string line;

  std::vector<std::vector<int>> points;

  while(std::getline(inputStream, line)){
    char delimeter = ',';
    std::stringstream ss(line);
    std::string word;
    std::vector<int> pos;
    while(std::getline(ss, word, delimeter)){
      pos.push_back(std::stoi(word));
    }
    points.push_back(pos);
  }

  int n = points.size();
  std::vector<std::pair<std::pair<int, int>, long double>> dis;

  for(int i=0; i<n; ++i){
    for(int j=i+1; j<n; ++j){
      std::vector<int> aPos = points[i], bPos = points[j];
      long double sum = 0;
      for(int k=0; k<3; ++k){
        long double difference =  (long double)(aPos[k] - bPos[k]) * (long double)(aPos[k] - bPos[k]);
        sum += difference;
      }
      long double rootSum = std::sqrt(sum);
      dis.push_back({{i, j}, rootSum});
    }
  }

  std::sort(dis.begin(), dis.end(), sortDis);

  std::vector<std::vector<int>> g(n);

  int connections = 1000;

  for(int i=0; i<dis.size() && connections; ++i){
    auto &[a, b] = dis[i].first;
    g[a].push_back(b);
    g[b].push_back(a);
    --connections;
  }

  std::vector<bool> vis(n, false);
  std::vector<int> sizes;
  int count = 0;

  for(int i=0; i<n; ++i){
    if(!vis[i]){
      count = 0;
      dfs(i, vis, g, count);
      sizes.push_back(count);
    }
  }

  std::sort(sizes.begin(), sizes.end(), std::greater<int>());
  unsigned long long ans = 1;
  for(int i=0; i<3; ++i)
    ans *= sizes[i];

  std::cout << ans << std::endl;

  return 0;
}

