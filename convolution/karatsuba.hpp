#pragma once
#include<vector>
#include<span>
#include "../math/util.hpp"
#include "../other/bit_ceil_func.hpp"
namespace karatsuba_impl{
template<typename T,int N>
void karatsuba_rec(std::span<T,N>a,std::span<T,N>b,std::span<T,N*2>c,std::span<T,N*2>buf){
  if constexpr(N<=16){
    for(int i=0;i<N;i++)for(int j=0;j<N;j++){
      c[i+j]+=a[i]*b[j];
    }
  }
  else{
    for(int i=0;i<N;i++)buf[i]=T();
    karatsuba_rec<T,N/2>(a.template first<N/2>(),b.template first<N/2>(),buf.template first<N>(),buf.template last<N>());
    for(int i=0;i<N;i++){
      c[i]+=buf[i];
      c[i+N/2]+=buf[i];
    }
    for(int i=0;i<N;i++)buf[i]=T();
    karatsuba_rec<T,N/2>(a.template last<N/2>(),b.template last<N/2>(),buf.template first<N>(),buf.template last<N>());
    for(int i=0;i<N;i++){
      c[i+N]+=buf[i];
      c[i+N/2]+=buf[i];
    }
    for(int i=0;i<N/2;i++){
      buf[i]=a[i]-a[i+N/2];
      buf[i+N/2]=b[i+N/2]-b[i];
    }
    karatsuba_rec<T,N/2>(buf.template first<N/2>(),buf.template subspan<N/2,N/2>(),c.template subspan<N/2,N>(),buf.template last<N>());
  }
}
template<typename T>
std::vector<T>karatsuba(std::vector<T>a,std::vector<T>b){
  int s=a.size()+b.size()-1;
  int n=ceil_pow2(std::max(a.size(),b.size()));
  a.resize(n),b.resize(n);
  std::vector<T>c(n*2);
  bit_ceil_func(n,[&]<int m>(){
    std::vector<T>buf(m*2);
    karatsuba_rec<T,m>(std::span<T,m>(a),std::span<T,m>(b),std::span<T,m*2>(c),std::span<T,m*2>(buf));
  });
  c.resize(s);
  return c;
}
}
using karatsuba_impl::karatsuba;