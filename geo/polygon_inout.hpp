#pragma once
#include<vector>
#include "point.hpp"
/*
1:内側
0:境界上
-1:外側
*/
template<typename T>
int polygon_inout(std::vector<Point<T>>a,Point<T>p){
  int cnt=0,n=a.size();
  for(int i=0;i<n;i++){
    if(a[i]==p)return 0;
    Point<T>b=a[i]-p,c=a[i+1==n?0:i+1]-p;
    if(cross(b,c)==0&&dot(b,c)<0)return 0;
    if(b.y>c.y)std::swap(b,c);
    if(b.y==0&&c.y==0)continue;
    if(b.y==0){
      if(b.x>0)cnt++;
    }
    else if(b.y<0&&c.y>0&&cross(c-b,-b)>0)cnt++;
  }
  return cnt%2?1:-1;
}