#pragma once
#include<vector>
#include<cassert>
#include<tuple>
#include<cmath>
#include<ranges>
#include<immintrin.h>
#include "../datastructure/csr_array.hpp"
#include "ntt.hpp"
template<typename T>
__attribute__((target("avx2")))
std::vector<T>static_range_convolution(const std::vector<T>&a,const std::vector<T>&b,const std::vector<std::tuple<int,int,int>>&query_){
  int n=a.size(),m=b.size();
  int q=query_.size();
  std::vector<std::pair<int,int>>query(q*2);
  std::vector<T>res(q);
  std::vector<T>asum(n+1),bsum(n+m+1);
  for(int i=0;i<n;i++)asum[i+1]=asum[i]+a[i];
  for(int i=0;i<m;i++)bsum[i+1]=bsum[i]+b[i];
  for(int i=m+1;i<n+m+1;i++)bsum[i]=bsum[m];
  for(auto [id,llw]:query_|std::views::enumerate){
    const auto&[l1,l2,w]=llw;
    assert(l1+w<=(int)a.size());
    assert(l2+w<=(int)b.size());
    query[id*2]=std::make_pair(l1,l2+w);
    query[id*2+1]=std::make_pair(l1+w,l2);
    res[id]=bsum[l2]*(asum[l1]-asum[l1+w]);
  }
  int s=std::max<int>(std::sqrt(n*std::log2(n))*4,1);
  unsigned*as=simd_buf::b,*bsums=simd_buf::b+n,*temp=simd_buf::b+n+n+m+1;
  if constexpr(std::numeric_limits<typename T::value_type>::digits<=32){
    using MM=Montgomery<T::mod()>;
    for(int i=0;i<n;i++)as[i]=a[i].val();
    for(int i=0;i<=n+m;i++)bsums[n+m-i]=bsum[i].val();
    int sz=n+n+m+1;
    for(int i=0;i<sz;i+=8){
      __m256i u=_mm256_load_si256((__m256i*)(as+i));
      mul_simd<MM>(u,MM::r2);
      _mm256_store_si256((__m256i*)(as+i),u);
    }
  }
  std::vector<std::pair<int,int>>init;
  for(auto [id,lw]:query|std::views::enumerate){
    auto&[l,w]=lw;
    int b_start=n+m-w;
    if(w<=s){
      int len=std::min(n-l,w);
      T v{};
      if constexpr(std::numeric_limits<typename T::value_type>::digits<=32){
        using MM=Montgomery<T::mod()>;
        __m256i sum=_mm256_setzero_si256();
        int p=0;
        while(p+8<=len){
          __m256i a8=_mm256_loadu_si256((__m256i*)(as+l+p));
          __m256i b8=_mm256_loadu_si256((__m256i*)(bsums+b_start+p));
          mul_simd<MM>(a8,b8);
          sum=add_simd<MM>(sum,a8);
          p+=8;
        }
        mul_simd<MM>(sum,1);
        _mm256_storeu_si256((__m256i*)temp,sum);
        for(int i=0;i<8;i++){
          if(temp[i]>=T::mod())temp[i]-=T::mod();
          v+=T::raw(temp[i]);
        }
        while(p<len)v+=a[l+p]*bsum[w-p],p++;
      }
      else{
        for(int i=0;i<len;i++){
          v+=a[l+i]*bsum[w-i];
        }
      }
      if(id&1)res[id/2]-=v;
      else res[id/2]+=v;
      continue;
    }
    int x=l/s*s,y=x+s;
    if(y>=n||l-x<y-l){
      T v{};
      w+=l-x;
      b_start=n+m-w;
      int len=l-x;
      if constexpr(std::numeric_limits<typename T::value_type>::digits<=32){
        using MM=Montgomery<T::mod()>;
        __m256i sum=_mm256_setzero_si256();
        int p=0;
        while(p+8<=len){
          __m256i a8=_mm256_loadu_si256((__m256i*)(as+x+p));
          __m256i b8=_mm256_loadu_si256((__m256i*)(bsums+b_start+p));
          mul_simd<MM>(a8,b8);
          sum=add_simd<MM>(sum,a8);
          p+=8;
        }
        mul_simd<MM>(sum,1);
        _mm256_storeu_si256((__m256i*)temp,sum);
        for(int i=0;i<8;i++){
          if(temp[i]>=T::mod())temp[i]-=T::mod();
          v+=T::raw(temp[i]);
        }
        while(p<len)v+=a[x+p]*bsum[w-p],p++;
      }
      else{
        for(int i=0;i<len;i++){
          v+=a[x+i]*bsum[w-i];
        }
      }
      if(id&1)res[id/2]+=v;
      else res[id/2]-=v;
      l=x;
    }
    else{
      T v{};
      int len=y-l;
      if constexpr(std::numeric_limits<typename T::value_type>::digits<=32){
        using MM=Montgomery<T::mod()>;
        __m256i sum=_mm256_setzero_si256();
        int p=0;
        while(p+8<=len){
          __m256i a8=_mm256_loadu_si256((__m256i*)(as+l+p));
          __m256i b8=_mm256_loadu_si256((__m256i*)(bsums+b_start+p));
          mul_simd<MM>(a8,b8);
          sum=add_simd<MM>(sum,a8);
          p+=8;
        }
        mul_simd<MM>(sum,1);
        _mm256_storeu_si256((__m256i*)temp,sum);
        for(int i=0;i<8;i++){
          if(temp[i]>=T::mod())temp[i]-=T::mod();
          v+=T::raw(temp[i]);
        }
        while(p<len)v+=a[l+p]*bsum[w-p],p++;
      }
      else{
        for(int i=0;i<len;i++){
          v+=a[l+i]*bsum[w-i];
        }
      }
      if(id&1)res[id/2]-=v;
      else res[id/2]+=v;
      w-=y-l;
      l=y;
    }
    if(w>0)init.emplace_back(l/s,id);
  }
  csr_array<int>g((n+s-1)/s,std::move(init));
  int cap=-1;
  std::vector<T>af,bf;
  T inv;
  for(int i=g.size()-1;i>=0;i--){
    if(n-i*s+(int)b.size()-1>cap){
      cap=ceil_pow2(n-i*s+b.size()-1);
      af.resize(cap),bf.resize(cap);
      std::fill(af.begin()+n-i*s,af.end(),T{});
      std::copy(a.begin()+i*s,a.end(),af.begin());
      std::fill(bf.begin()+b.size(),bf.end(),T{});
      std::copy(b.begin(),b.end(),bf.begin());
      dft(af),dft(bf);
      inv=T(cap).inv();
    }
    else{
      std::fill(af.begin()+n-i*s,af.end(),T{});
      std::copy(a.begin()+i*s,a.end(),af.begin());
      dft(af);
    }
    for(int j=0;j<cap;j++)af[j]*=bf[j]*inv;
    idft(af);
    for(int j=1;j<cap;j++)af[j]+=af[j-1];
    for(int j:g[i]){
      int w=query[j].second;
      if(j&1)res[j/2]-=af[w-1];
      else res[j/2]+=af[w-1];
    }
  }
  return res;
}