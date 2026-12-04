#define PROBLEM "https://onlinejudge.u-aizu.ac.jp/problems/CGL_3_C"
#include "geo/polygon_inout.hpp"
#include<iostream>
int main(){
  int n;
  std::cin>>n;
  std::vector<Point<int>>a(n);
  for(int i=0;i<n;i++)std::cin>>a[i];
  int q;
  std::cin>>q;
  while(q--){
    Point<int>q;
    std::cin>>q;
    std::cout<<polygon_inout(a,q)+1<<'\n';
  }
}