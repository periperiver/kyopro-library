#pragma once
#include<iostream>
#include<random>
#include<concepts>
namespace Random{
  const long long seed=[](){
    long long res=
    #ifdef FIX
    0715;
    #else
    std::random_device{}();
    #endif
    #ifdef PROBLEM
    std::cerr<<"seed="<<res<<std::endl;
    #endif
    return res;
  }();
  std::mt19937_64 mt(seed);
  template<std::integral T>T get(){return mt();}
  template<std::floating_point T>T get(){return T(mt())/T(1-ull);}
  template<std::integral T>T range(T n){return mt()%n;}
  template<std::integral T>T range(T l,T r){return l+mt()%(r-l);}
  template<std::integral T>std::pair<T,T>distinct(T n){
    T l=mt()%n,r=mt()%(n-1);
    if(l<=r)r++;
    if(l>r)std::swap(l,r);
    return std::make_pair(l,r);
  }
}