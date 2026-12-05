#define PROBLEM "https://judge.yosupo.jp/problem/bitwise_and_convolution"
#include "other/bitwise_transform.hpp"
#include "math/modint.hpp"
#include "fastio.hpp"
#include "monoid/add.hpp"
using mint=mint998;
int main(){
  int n;
  rd(n);
  std::vector<mint>a(1<<n),b(1<<n);
  for(mint&x:a){
    int v;
    rd(v);
    x=mint::raw(v);
  }
  for(mint&x:b){
    int v;
    rd(v);
    x=mint::raw(v);
  }
  bitwise_transform<MonoidAdd<mint>,false,true>(a);
  bitwise_transform<MonoidAdd<mint>,false,true>(b);
  for(int i=0;i<(1<<n);i++)a[i]*=b[i];
  bitwise_transform<MonoidAdd<mint>,true,true>(a);
  for(int i=0;i<(1<<n);i++)wt(a[i].val()),wt(" \n"[i+1==(1<<n)]);
}