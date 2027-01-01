#pragma once
#include<type_traits>
#include<immintrin.h>
#include<bit>
namespace bit01_impl{
struct Pre{
  alignas(64) int mask[16][16];
  constexpr Pre():mask{}{
    for(int i=0;i<16;i++)for(int j=0;j<16;j++){
      if(i<=j)mask[i][j]=-1;
      else mask[i][j]=0;
    }
  }
}constexpr pre;
template<int m>struct bit_simd;
template<int m>
requires(m<=16)
struct bit_simd<m>{
private:
  alignas(64)int a[16];
public:
  bit_simd():a{}{}
  __attribute__((target("avx512f")))
  inline void add(int i,int x){
    __m512i msk=_mm512_load_epi32(pre.mask[i]);
    __m512i y=_mm512_set1_epi32(x);
    __m512i b=_mm512_load_epi32(a);
    b=_mm512_add_epi32(b,_mm512_and_si512(msk,y));
    _mm512_store_epi32(a,b);
  }
  inline int sum(int r)const{
    return r?a[r-1]:0;
  }
};
template<int m>
requires(m>16)
struct bit_simd<m>{
private:
  alignas(64)int a[(m+15)/16*16];
  bit_simd<(m+15)/16>bit;
public:
  bit_simd():a{},bit{}{}
  __attribute__((target("avx512f")))
  inline void add(int i,int x){
    __m512i msk=_mm512_load_epi32(pre.mask[i&15]);
    __m512i y=_mm512_set1_epi32(x);
    __m512i b=_mm512_load_epi32(a+(i&~15));
    b=_mm512_add_epi32(b,_mm512_and_si512(msk,y));
    _mm512_store_epi32(a+(i&~15),b);
    bit.add(i/16,x);
  }
  inline int sum(int r)const{
    return (r&15?a[r-1]:0)+bit.sum(r/16);
  }
};
template<int n>
struct BinaryIndexedTree01{
  static_assert(1<=n);
private:
  bit_simd<(n+63)/64>bit;
  unsigned long long a[(n+63)/64];
public:
  BinaryIndexedTree01():bit{},a{}{}
  inline void set(int i,int x){
    if(a[i>>6]>>(i&63)&1){
      if(x==0){
        a[i>>6]^=1ull<<(i&63);
        bit.add(i>>6,-1);
      }
    }
    else{
      if(x==1){
        a[i>>6]|=1ull<<(i&63);
        bit.add(i>>6,1);
      }
    }
  }
  inline int sum(int r)const{
    return (r&63?std::popcount(a[r>>6]&((1ull<<(r&63))-1)):0)+bit.sum(r>>6);
  }
  inline int sum(int l,int r)const{return sum(r)-sum(l);}
};
}
using bit01_impl::BinaryIndexedTree01;