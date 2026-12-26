#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "math/ext_gcd.hpp"
#include "random/generator.hpp"
#include<iostream>
#include<cassert>
int main(){
  for(int m=1;m<=100;m++){
    for(int a=0;a<m;a++)for(int b=0;b<m;b++){
      auto [c,d]=linear_equation(a,b,m);
      for(int x=0;x<m;x++){
        bool f=(a*x)%m==b;
        bool g=c!=-1&&(x-c)%d==0;
        assert(f==g);
      }
    }
  }
  for(int t=0;t<100;t++){
    long long m=Random::range(1ll,1ll<<60);
    long long a=Random::range(m),b=Random::range(m);
    auto [c,d]=linear_equation(a,b,m);
    if(c==-1)continue;
    assert((__int128_t)a*c%m==b);
    assert((__int128_t)a*(c+d)%m==b);
  }
  int a,b;
  std::cin>>a>>b;
  std::cout<<a+b<<std::endl;
}