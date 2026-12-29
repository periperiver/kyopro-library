#pragma once
#include<vector>
#include<array>
#include<cassert>
#include<concepts>
#include<immintrin.h>
#include "../datastructure/ptr_fast.hpp"
template<std::integral T>
__attribute__((target("avx2")))
long long count_less_xor(std::vector<T>a,T k){
  assert(0<=k);
  T mx=k;
  for(T x:a){
    assert(x>=0);
    if(mx<x)mx=x;
  }
  int lg=1;
  while((T(1)<<(lg*3))<=mx)lg++;
  struct node{
    using np=ptr_fast<node>;
    alignas(32) int sum[8];
    std::array<np,8>ch;
    node():sum{},ch{}{}
    __attribute__((target("avx2")))
    void query(__m256i&to,const __m256i&add){
      __m256i val=_mm256_load_si256((__m256i*)sum);
      to=_mm256_add_epi32(to,_mm256_and_si256(add,val));
    }
  };
  using np=typename node::np;
  np root=np::make();
  alignas(32)int num[8],sum[8];
  for(int i=0;i<8;i++)num[i]=i,sum[i]=0;
  __m256i id=_mm256_load_si256((__m256i*)(num));
  long long res=0;
  for(T x:a){
    np nd=root;
    __m256i sum8=_mm256_load_si256((__m256i*)(sum));
    for(int i=lg-1;nd&&i>=0;i--){
      int v=x>>(i*3)&7;
      int kw=k>>(i*3)&7;
      nd->query(sum8,_mm256_cmpgt_epi32(_mm256_set1_epi32(kw),_mm256_xor_si256(id,_mm256_set1_epi32(v))));
      nd=nd->ch[v^kw];
    }
    _mm256_store_si256((__m256i*)(sum),sum8);
    for(int i=0;i<8;i++)res+=sum[i],sum[i]=0;
    if(nd)res+=nd->sum[0];
    nd=root;
    for(int i=lg-1;i>=0;i--){
      int v=x>>(i*3)&7;
      nd->sum[v]++;
      if(!(nd->ch[v]))nd->ch[v]=np::make();
      nd=nd->ch[v];
    }
    nd->sum[0]++;
  }
  np::clear();
  return res;
}