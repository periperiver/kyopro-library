#pragma once
#include<limits>
template<int lg=0>
void bit_ceil_func(int n,auto f){
  if constexpr(lg<30){
    if((n-1)>>lg)bit_ceil_func<lg+1>(n,f);
    else{
      f.template operator()<(1<<lg)>();
    }
  }
}