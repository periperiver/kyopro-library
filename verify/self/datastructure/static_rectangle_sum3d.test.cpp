#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "datastructure/static_rectangle_sum3d.hpp"
#include<iostream>
#include<cassert>
#include "random/generator.hpp"
#include "monoid/add.hpp"
#include "monoid/mul.hpp"
#include "monoid/xor.hpp"
#include "math/modint.hpp"
using mint=mint998;
template<typename I,typename S>
std::vector<std::tuple<I,I,I,S>>gen_a(int n,I lim,long long l,long long r){
  std::vector<std::tuple<I,I,I,S>>res(n);
  for(auto&[x,y,z,v]:res){
    x=Random::range(-lim,lim+1);
    y=Random::range(-lim,lim+1);
    z=Random::range(-lim,lim+1);
    v=Random::range(l,r);
  }
  return res;
}
template<typename I>
std::vector<std::tuple<I,I,I,I,I,I>>gen_q(int q,I lim){
  std::vector<std::tuple<I,I,I,I,I,I>>res(q);
  for(auto&[lx,rx,ly,ry,lz,rz]:res){
    lx=Random::range(-lim,lim+1);
    rx=Random::range(-lim,lim+1);
    ly=Random::range(-lim,lim+1);
    ry=Random::range(-lim,lim+1);
    lz=Random::range(-lim,lim+1);
    rz=Random::range(-lim,lim+1);
    if(lx>rx)std::swap(lx,rx);
    if(ly>ry)std::swap(ly,ry);
    if(lz>rz)std::swap(lz,rz);
  }
  return res;
}
template<typename I,typename M>
std::vector<typename M::S>naive(std::vector<std::tuple<I,I,I,typename M::S>>points,std::vector<std::tuple<I,I,I,I,I,I>>query){
  std::vector<typename M::S>res;
  for(auto [lx,rx,ly,ry,lz,rz]:query){
    typename M::S&now=res.emplace_back(M::e());
    for(auto [x,y,z,v]:points){
      if(lx<=x&&x<rx){
        if(ly<=y&&y<ry){
          if(lz<=z&&z<rz){
            now=M::op(now,v);
          }
        }
      }
    }
  }
  return res;
}
template<typename I,typename M>
void test(std::vector<std::tuple<I,I,I,typename M::S>>points,std::vector<std::tuple<I,I,I,I,I,I>>query){
  assert((static_rectangle_sum3d<I,M>(points,query)==naive<I,M>(points,query)));
}
int main(){
  for(int n=1;n<=100;n++){
    for(int q:{1,2,3,4,5,10,100}){
      for(int t=0;t<10;t++){
        {
          auto a=gen_a<int,mint>(n,10,0,mint::mod());
          auto b=gen_q<int>(q,10);
          test<int,MonoidAdd<mint>>(a,b);
        }
        {
          auto a=gen_a<int,mint>(n,10,1,mint::mod());
          auto b=gen_q<int>(q,10);
          test<int,MonoidMul<mint>>(a,b);
        }
        {
          auto a=gen_a<int,int>(n,10,0,1<<10);
          auto b=gen_q<int>(q,10);
          test<int,MonoidXor<int>>(a,b);
        }
        {
          auto a=gen_a<long long,mint>(n,100000000000,0,mint::mod());
          auto b=gen_q<long long>(q,100000000000);
          test<long long,MonoidAdd<mint>>(a,b);
        }
        {
          auto a=gen_a<long long,mint>(n,100000000000,1,mint::mod());
          auto b=gen_q<long long>(q,100000000000);
          test<long long,MonoidMul<mint>>(a,b);
        }
        {
          auto a=gen_a<long long,long long>(n,100000000000,0,1ll<<60);
          auto b=gen_q<long long>(q,100000000000);
          test<long long,MonoidXor<long long>>(a,b);
        }
      }
    }
  }
  int a,b;
  std::cin>>a>>b;
  std::cout<<a+b<<std::endl;
}