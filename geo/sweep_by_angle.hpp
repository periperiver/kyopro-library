#pragma once
#include "argsort.hpp"
#include<cassert>
#include<numeric>
template<typename T>
std::vector<int>sweep_by_angle(const std::vector<Point<T>>&a){
  assert(std::is_sorted(a.begin(),a.end()));
  int n=a.size();
  std::vector<std::pair<int,int>>ord;
  ord.reserve(n*(n-1));
  for(int i=0;i<n;i++)for(int j=0;j<n;j++)if(a[i]!=a[j])ord.emplace_back(i,j);
  std::sort(ord.begin(),ord.end(),[&](const std::pair<int,int>&lhs,const std::pair<int,int>&rhs){
    Point<T> p=(a[lhs.first]-a[lhs.second]).rot90();
    Point<T> q=(a[rhs.first]-a[rhs.second]).rot90();
    if(dot(p,q)>0&&cross(p,q)==0){
      if(dot(a[lhs.first],p)!=dot(a[rhs.first],p))return dot(a[lhs.first],p)<dot(a[rhs.first],p);
      Point<T> d=a[lhs.first]-a[lhs.second];
      T d1=dot(d,a[lhs.second]),d2=dot(d,a[rhs.second]);
      if(d1!=d2)return d1<d2;
      d1=dot(d,a[lhs.first]),d2=dot(d,a[rhs.first]);
      if(d1!=d2)return d1<d2;
      if(lhs.first!=rhs.first)return lhs.first>rhs.first;
      else return lhs.second<rhs.second;
    }
    return arg_comp(p,q);
  });
  std::vector<int>pos(n);
  std::iota(pos.begin(),pos.end(),0);
  std::vector<int>res;
  res.reserve(n*(n-1));
  for(auto [i,j]:ord){
    assert(std::abs(pos[i]-pos[j])==1);
    res.push_back(std::min(pos[i],pos[j]));
    std::swap(pos[i],pos[j]);
  }
  return res;
}