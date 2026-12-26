#define PROBLEM "https://judge.yosupo.jp/problem/convolution_mod_2_64"
#include "convolution/karatsuba.hpp"
#include "fastio.hpp"
int main(){
  int n,m;
  rd(n),rd(m);
  std::vector<unsigned long long>a(n),b(m);
  for(unsigned long long&x:a)rd(x);
  for(unsigned long long&x:b)rd(x);
  a=karatsuba(std::move(a),std::move(b));
  for(int i=0;i<n+m-1;i++)wt(a[i]),wt(" \n"[i+1==n+m-1]);
}