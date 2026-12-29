#define PROBLEM "https://judge.yosupo.jp/problem/area_of_union_of_rectangles"
#include "geo/union_rectangles3d.hpp"
#include "fastio.hpp"
int main(){
  int n;
  rd(n);
  std::vector<std::tuple<int,int,int,int,int,int>>a(n);
  for(auto&[lx,rx,ly,ry,lz,rz]:a){
    rd(lx),rd(ly),rd(rx),rd(ry);
    lz=0,rz=1;
  }
  wt(union_rectangles3d<int,long long>(a)),wt('\n');
}