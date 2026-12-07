#pragma once
#include<vector>
#include<cassert>
#include "rolling_hash_base.hpp"
struct RollingHash{
private:
  int n;
  std::vector<mint61>dat;
public:
  RollingHash(){}
  template<typename T>
  RollingHash(const T&s):n(s.size()){
    RollingHashBase::resize(s.size());
    dat.resize(s.size()+1);
    dat[0]=0;
    for(int i=1;i<dat.size();i++)dat[i]=dat[i-1]*RollingHashBase::base+s[i-1];
  }
  RH get(int l,int r)const{
    assert(0<=l&&l<=r&&r<=n);
    RH res;
    res.g=RollingHashBase::power[r-l];
    res.v=dat[r]-dat[l]*res.g;
    return res;
  }
  template<typename T>
  RH get_repeated(T l,T r)const{
    assert(0<=l&&l<=r);
    if(l/n==r/n)return get(l%n,r%n);
    RH res;
    res+=get(l%n,n);
    l=l/n*n+1;
    res+=get(0,n)*((r-l)/n);
    res+=get(0,r%n);
    return res;
  }
};