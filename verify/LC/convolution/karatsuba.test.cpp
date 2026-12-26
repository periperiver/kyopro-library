#define PROBLEM "https://judge.yosupo.jp/problem/convolution_F_2_64"
#include "convolution/karatsuba.hpp"
#include "fastio.hpp"
#include "math/gf2.hpp"
int main(){
  int n,m;
  rd(n),rd(m);
  std::vector<gf2>a(n),b(m);
  for(gf2&x:a){
    unsigned long long v;
    rd(v);
    x=v;
  }
  for(gf2&x:b){
    unsigned long long v;
    rd(v);
    x=v;
  }
  a=karatsuba(std::move(a),std::move(b));
  for(int i=0;i<n+m-1;i++)wt(a[i].val()),wt(" \n"[i+1==n+m-1]);
}