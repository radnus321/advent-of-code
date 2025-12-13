#include <algorithm>
#include <cstdlib>
#include <iostream>
#include<fstream>
#include <string>
#include <vector>
#include <map>
#include <set>

#define int long long int

int crossProduct(const std::pair<int, int> a, const std::pair<int, int> b, const std::pair<int, int> c){
  return (b.first - a.first) * (c.second - a.second) - (b.second - a.second) * (c.first - a.first);
}

bool isPointOnSegment(const std::pair<int, int> point, const std::pair<int, int> a, const std::pair<int, int> b){
  return crossProduct(a, b, point) == 0
    && point.first >= std::min(a.first, b.first)
    && point.first <= std::max(a.first, b.first)
    && point.second >= std::min(a.second, b.second)
    && point.second <= std::max(a.second, b.second);
}

bool isInside(const std::pair<int, int> &point, const std::vector<std::pair<int, int>> &arr){
  int n = arr.size();
  int windingNumber = 0;

  for(int i=0; i<n; ++i){
    std::pair<int, int> p1 = arr[i], p2 = arr[(i + 1) % n];
    if(isPointOnSegment(point, p1, p2))
      return 1;
    if(p1.second <= point.second){
      if(p2.second > point.second && crossProduct(p1, p2, point) > 0)
        ++windingNumber;
    }else{
      if(p2.second <= point.second && crossProduct(p1, p2, point) < 0)
        --windingNumber;
    }
  }
  return windingNumber;
}

int32_t main(){
  std::ifstream inputStream("input.txt");
  std::string line;

  std::vector<std::pair<int, int>> arr;
  std::set<int> rowIndicesSet, colIndicesSet;

  while(std::getline(inputStream, line)){
    size_t commaPos = line.find(',');
    int y = (double)std::stoi(line.substr(0, commaPos));
    int x = (double)std::stoi(line.substr(commaPos + 1));

    rowIndicesSet.insert(x);
    colIndicesSet.insert(y);

    arr.push_back({x, y});
  }

  std::vector<int> rowIndices(rowIndicesSet.begin(), rowIndicesSet.end());
  std::vector<int> colIndices(colIndicesSet.begin(), colIndicesSet.end());
  std::map<int, int> xPointToIndex, yPointToIndex;
  int n = rowIndices.size(), m = colIndices.size();

  for(int i=0; i<n; ++i)
    xPointToIndex[rowIndices[i]] = i;

  for(int i=0; i<m; ++i)
    yPointToIndex[colIndices[i]] = i;

  std::vector<std::vector<bool>> grid = std::vector(n, std::vector<bool>(m , false));

  bool isClockwise = false;

  // if(arr[0].first == arr[1].first)
  //   isClockwise = true;

  // std::cout << "isClockwise: " << isClockwise << std::endl;


  for(int i=0; i<n; ++i){
    for(int j=0; j<m; ++j){
      if(isInside({rowIndices[i], colIndices[j]}, arr))
        grid[i][j] = true;
    }
  }

  // for(int i=0; i<n; ++i){
  //   for(int j=0; j<m; ++j){
  //     if(grid[i][j])
  //       std::cout << "x" << " ";
  //     else
  //       std::cout << "." << " ";
  //   }
  //   std::cout << std::endl;
  // }

  long long ans = -1;

  for(int i=0; i<arr.size(); ++i){
    for(int j=i+1; j<arr.size(); ++j){
      int x1 = xPointToIndex[std::min(arr[i].first, arr[j].first)];
      int x2 = xPointToIndex[std::max(arr[i].first, arr[j].first)];
      int y1 = yPointToIndex[std::min(arr[i].second, arr[j].second)];
      int y2 = yPointToIndex[std::max(arr[i].second, arr[j].second)];

      // std::cout << x1 << " " << x2 << " " << y1 << " " << y2 << std::endl;

      bool allInside = true;

      for(int x=x1; x<=x2 && allInside; ++x){
        for(int y=y1; y<=y2 && allInside; ++y){
          if(!grid[x][y])        
            allInside = false;
        }
      }

      if(allInside){
        int px1 = rowIndices[x1], px2 = rowIndices[x2], py1 = colIndices[y1], py2 = colIndices[y2];
        ans = std::max(ans, ((long long)px2 - (long long)px1 + 1) * ((long long)py2 - (long long)py1 + 1));
      }
    }
  }

  std::cout << ans << std::endl;

  return 0;
}

