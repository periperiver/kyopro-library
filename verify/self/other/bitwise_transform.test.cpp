#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "other/bitwise_transform.hpp"
#include "math/modint.hpp"
#include "monoid/add.hpp"
#include "monoid/mul.hpp"
#include "random/generator.hpp"
using mint=mint107;
std::vector<mint>naive(std::vector<mint>a,std::vector<mint>b){
  std::vector<mint>res(a.size());
  for(int i=0;i<(int)a.size();i++)for(int j=0;j<(int)b.size();j++){
    res[i|j]+=a[i]*b[j];
  }
  return res;
}
std::vector<mint>solve(std::vector<mint>a,std::vector<mint>b){
  bitwise_transform<MonoidAdd<mint>>(a);
  bitwise_transform<MonoidAdd<mint>>(b);
  for(int i=0;i<(int)a.size();i++)a[i]*=b[i];
  bitwise_transform<MonoidAdd<mint>,true>(a);
  return a;
}
void test_or(int n){
  std::vector<mint>a(1<<n),b(1<<n);
  for(int i=0;i<(1<<n);i++)a[i]=Random::range(mint::mod());
  for(int i=0;i<(1<<n);i++)b[i]=Random::range(mint::mod());
  assert(naive(a,b)==solve(a,b));
}
void test_mul(int n){
  std::vector<mint>a(1<<n);
  for(int i=0;i<(1<<n);i++)a[i]=Random::range(mint::mod());
  std::vector<mint>b(a);
  bitwise_transform<MonoidMul<mint>>(b);
  for(int i=0;i<(1<<n);i++){
    mint v=1;
    for(int j=0;j<(1<<n);j++)if((j&i)==j)v*=a[j];
    assert(v==b[i]);
  }
}
int main(){
  for(int n=0;n<8;n++){
    for(int t=0;t<100;t++){
      test_or(n);
      test_mul(n);
    }
  }
  int a,b;
  std::cin>>a>>b;
  std::cout<<a+b<<std::endl;
}