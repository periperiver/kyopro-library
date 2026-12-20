#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "datastructure/bit01.hpp"
#include "random/generator.hpp"
#include "datastructure/segmenttree.hpp"
#include "monoid/add.hpp"
#include<cassert>
#include<iostream>
template<int n>
void test(int q){
  BinaryIndexedTree01<n>bit;
  SegmentTree<MonoidAdd<int>>seg(n);
  while(q--){
    int i=Random::range(n);
    int x=Random::range(2);
    bit.set(i,x);
    seg.set(i,x);
    auto [l,r]=Random::distinct(n+1);
    assert(bit.sum(l,r)==seg.prod(l,r));
  }
}
int main(){
  for(int t=0;t<20;t++){
    test<1>(10);
    test<10>(100);
    test<128>(100);
    test<1000>(1000);
    test<(1<<16)>(100000);
    test<200000>(100000);
  }
  int a,b;
  std::cin>>a>>b;
  std::cout<<a+b<<std::endl;
}