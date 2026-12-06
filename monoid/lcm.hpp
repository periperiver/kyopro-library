#pragma once
#include<limits>
#include "gcd.hpp"
template<typename T>
struct MonoidLCM{
  using S=T;
  static S op(S x,S y){
    if(x==0&&y==0)return 0;
    x/=MonoidGCD<S>::op(x,y);
    if(x<=std::numeric_limits<S>::max()/y)return x*y;
    else return std::numeric_limits<S>::max();
  }
  static S e(){return 1;}
  static void revS(S&){}
};