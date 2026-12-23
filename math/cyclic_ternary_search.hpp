#pragma once
#include<utility>
#include<functional>
template<typename U,typename Func>
std::pair<U,decltype(std::declval<Func>()(0))>cyclic_ternary_search(U n,const Func&f){
  using T=decltype(std::declval<Func>()(0));
  U s=1,t=1;
  while(s<n)std::swap(s+=t,t);
  U a=n-s,b=n+t;
  U x=n;
  T fx=f(0),fy;
  while(x-a!=b-x){
    U y=a+b-x;
    if(y<0||n*2<=y||fx<(fy=f(y>=n?y-n:y)))b=a,a=y;
    else a=x,x=y,fx=fy;
  }
  return std::make_pair(x>=n?x-n:x,fx);
}