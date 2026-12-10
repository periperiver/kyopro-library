#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "datastructure/persistent/binary_trie.hpp"
#include "random/generator.hpp"
#include<iostream>
#include<vector>
template<typename T>
void test(int n,int q,int w){
  std::vector<T>a(n);
  for(int i=0;i<n;i++)a[i]=Random::range<T>(T(1)<<w);
  std::vector<PersistentBinaryTrie<T>>bt(n+1);
  for(int i=0;i<n;i++){
    bt[i+1]=bt[i].insert(a[i]);
  }
  auto xor_min_naive=[&](int l,int r,T x)->T {
    T res=x^a[l];
    for(int i=l+1;i<r;i++)res=std::min(res,a[i]^x);
    return res;
  };
  auto xor_max_naive=[&](int l,int r,T x)->T {
    T res=x^a[l];
    for(int i=l+1;i<r;i++)res=std::max(res,a[i]^x);
    return res;
  };
  auto xor_min=[&](int l,int r,T x)->T {
    auto ndl=bt[l].root;
    auto ndr=bt[r].root;
    auto get_cnt=[&](auto nd,int dir)->int {
      if(!nd)return 0;
      if(nd->ch[dir])return nd->ch[dir]->cnt;
      else return 0;
    };
    T res=0;
    for(int i=PersistentBinaryTrie<T>::dep-1;i>=0;i--){
      int dir=x>>i&1;
      int cnt=get_cnt(ndr,dir)-get_cnt(ndl,dir);
      if(cnt){
        if(ndl)ndl=ndl->ch[dir];
        if(ndr)ndr=ndr->ch[dir];
      }
      else{
        if(ndl)ndl=ndl->ch[!dir];
        if(ndr)ndr=ndr->ch[!dir];
        res|=T(1)<<i;
      }
    }
    return res;
  };
  auto xor_max=[&](int l,int r,T x)->T {
    auto ndl=bt[l].root;
    auto ndr=bt[r].root;
    auto get_cnt=[&](auto nd,int dir)->int {
      if(!nd)return 0;
      if(nd->ch[dir])return nd->ch[dir]->cnt;
      else return 0;
    };
    T res=0;
    for(int i=PersistentBinaryTrie<T>::dep-1;i>=0;i--){
      int dir=!(x>>i&1);
      int cnt=get_cnt(ndr,dir)-get_cnt(ndl,dir);
      if(cnt){
        if(ndl)ndl=ndl->ch[dir];
        if(ndr)ndr=ndr->ch[dir];
        res|=T(1)<<i;
      }
      else{
        if(ndl)ndl=ndl->ch[!dir];
        if(ndr)ndr=ndr->ch[!dir];
      }
    }
    return res;
  };
  while(q--){
    auto [l,r]=Random::distinct(n+1);
    T x=Random::range<T>(T(1)<<w);
    assert(xor_min_naive(l,r,x)==xor_min(l,r,x));
    assert(xor_max_naive(l,r,x)==xor_max(l,r,x));
  }
}
int main(){
  for(int n=1;n<=100;n++){
    for(int q:{1,5,100}){
      test<int>(n,q,3);
      test<int>(n,q,10);
      test<int>(n,q,30);
      test<long long>(n,q,60);
    }
  }
  int a,b;
  std::cin>>a>>b;
  std::cout<<a+b<<std::endl;
}