#pragma once
#include<vector>
#include<cassert>
#include<tuple>
#include<cmath>
#include<ranges>
#include "../datastructure/csr_array.hpp"
#include "ntt.hpp"
template<typename T>
std::vector<T>static_range_convolution(const std::vector<T>&a,const std::vector<T>&b,const std::vector<std::tuple<int,int,int>>&query_){
  int q=query_.size();
  std::vector<std::pair<int,int>>query(q*2);
  std::vector<T>res(q);
  std::vector<T>asum(a.size()+1),bsum(a.size()+b.size()+1);
  for(int i=0;i<(int)a.size();i++)asum[i+1]=asum[i]+a[i];
  for(int i=0;i<(int)b.size();i++)bsum[i+1]=bsum[i]+b[i];
  for(int i=b.size()+1;i<(int)bsum.size();i++)bsum[i]=bsum[b.size()];
  for(auto [id,llw]:query_|std::views::enumerate){
    const auto&[l1,l2,w]=llw;
    assert(l1+w<=(int)a.size());
    assert(l2+w<=(int)b.size());
    query[id*2]=std::make_pair(l1,l2+w);
    query[id*2+1]=std::make_pair(l1+w,l2);
    res[id]=bsum[l2]*(asum[l1]-asum[l1+w]);
  }
  int n=a.size();
  int s=std::max<int>(std::sqrt(n),1);
  csr_array<int>g((n+s-1)/s,[&](){
    std::vector<std::pair<int,int>>init;
    for(auto [id,lw]:query|std::views::enumerate){
      auto&[l,w]=lw;
      if(w<=s){
        int len=std::min(n-l,w);
        T v{};
        for(int i=0;i<len;i++){
          v+=a[l+i]*bsum[w-i];
        }
        if(id&1)res[id/2]-=v;
        else res[id/2]+=v;
        continue;
      }
      int x=l/s*s,y=x+s;
      if(y>=n||l-x<y-l){
        T v{};
        w+=l-x;
        for(int i=0;i<l-x;i++){
          v+=a[x+i]*bsum[w-i];
        }
        if(id&1)res[id/2]+=v;
        else res[id/2]-=v;
        l=x;
      }
      else{
        T v{};
        for(int i=0;i<y-l;i++){
          v+=a[l+i]*bsum[w-i];
        }
        if(id&1)res[id/2]-=v;
        else res[id/2]+=v;
        w-=y-l;
        l=y;
      }
      if(w>0)init.emplace_back(l/s,id);
    }
    return std::move(init);
  }());
  for(int i=0;i<g.size();i++){
    int l=i*s;
    std::vector<T>c(a.begin()+i*s,a.end());
    c=ntt_convolution(c,b);
    for(int j=1;j<(int)c.size();j++)c[j]+=c[j-1];
    for(int j:g[i]){
      int w=query[j].second;
      int len=std::min(n-l,w);
      if(j&1)res[j/2]-=c[w-1];
      else res[j/2]+=c[w-1];
    }
  }
  return res;
}