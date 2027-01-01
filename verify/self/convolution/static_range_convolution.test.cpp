#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "convolution/static_range_convolution.hpp"
#include "math/modint.hpp"
#include "random/generator.hpp"
#include<cassert>
using mint=mint998;
using mint2=mint6124;
template<typename T>
std::vector<T>gen(int n){
  std::vector<T>res(n);
  for(T&x:res)x=Random::range(T::mod());
  return res;
}
template<typename T>
std::vector<T>naive(std::vector<T>a,std::vector<T>b,std::vector<std::tuple<int,int,int>>query){
  std::vector<T>res;
  for(auto [l1,l2,w]:query){
    T&x=res.emplace_back();
    for(int i=0;i<w;i++)for(int j=0;j<w-i;j++)x+=a[l1+i]*b[l2+j];
  }
  return res;
}
template<typename T>
void test(std::vector<T>a,std::vector<T>b,std::vector<std::tuple<int,int,int>>query){
  assert(static_range_convolution(a,b,query)==naive(a,b,query));
}
int main(){
  for(int n=1;n<=10;n++)for(int m=1;m<=10;m++){
    for(int q:{1,2,5,10,100}){
      {
        std::vector<mint>a=gen<mint>(n),b=gen<mint>(m);
        std::vector<std::tuple<int,int,int>>query;
        for(int k=0;k<q;k++){
          int w=Random::range(1,std::min(n,m)+1);
          int l1=Random::range(n-w+1),l2=Random::range(m-w+1);
          query.emplace_back(l1,l2,w);
        }
        test(a,b,query);
      }
      {
        std::vector<mint2>a=gen<mint2>(n),b=gen<mint2>(m);
        std::vector<std::tuple<int,int,int>>query;
        for(int k=0;k<q;k++){
          int w=Random::range(1,std::min(n,m)+1);
          int l1=Random::range(n-w+1),l2=Random::range(m-w+1);
          query.emplace_back(l1,l2,w);
        }
        test(a,b,query);
      }
    }
  }
  for(int n=11;n<=200;n++){
    for(int q:{1,2,5,10,100,1000}){
      {
        std::vector<mint>a=gen<mint>(n),b=gen<mint>(n);
        std::vector<std::tuple<int,int,int>>query;
        for(int k=0;k<q;k++){
          int w=Random::range(1,n+1);
          int l1=Random::range(n-w+1),l2=Random::range(n-w+1);
          query.emplace_back(l1,l2,w);
        }
        test(a,b,query);
      }
      {
        std::vector<mint2>a=gen<mint2>(n),b=gen<mint2>(n);
        std::vector<std::tuple<int,int,int>>query;
        for(int k=0;k<q;k++){
          int w=Random::range(1,n+1);
          int l1=Random::range(n-w+1),l2=Random::range(n-w+1);
          query.emplace_back(l1,l2,w);
        }
        test(a,b,query);
      }
    }
  }
  int a,b;
  std::cin>>a>>b;
  std::cout<<a+b<<std::endl;
}