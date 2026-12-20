#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "datastructure/static_range_sum.hpp"
#include "random/generator.hpp"
#include<iostream>
#include<cassert>
void test(int n,int q,int lim){
  std::vector<int>a(lim+1);
  StaticRangeSum<int,int>s;
  for(int i=0;i<n;i++){
    auto [l,r]=Random::distinct(lim+1);
    int v=Random::range(1,100);
    a[l]+=v;
    a[r]-=v;
    s.add(l,r,v);
  }
  for(int i=0;i<lim;i++)a[i+1]+=a[i];
  for(int i=lim-1;i>=0;i--)a[i]+=a[i+1];
  s.build();
  while(q--){
    auto [l,r]=Random::distinct(lim+1);
    assert(a[l]-a[r]==s.sum(l,r));
  }
}
int main(){
  for(int n=0;n<=100;n++){
    for(int q:{1,2,5,100}){
      test(n,q,10);
      test(n,q,100);
      test(n,q,10000);
    }
  }
  int a,b;
  std::cin>>a>>b;
  std::cout<<a+b<<std::endl;
}