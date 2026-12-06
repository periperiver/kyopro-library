#pragma once
template<typename T>
struct MonoidGCD{
  using S=T;
  static S op(S x,S y){
    if(x<0)x=-x;
    if(y<0)y=-y;
    if(x>y)std::swap(x,y);
    while(y>0){
      std::swap(x%=y,y);
    }
    return x;
  }
  static S e(){return 0;}
  static void revS(S&){}
  template<typename U>
  static S pow(S x,U){return x;}
};