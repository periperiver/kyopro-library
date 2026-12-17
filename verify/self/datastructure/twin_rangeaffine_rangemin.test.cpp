#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "datastructure/twin_rangeaffine_rangemin.hpp"
#include<iostream>
#include "random/generator.hpp"
template<typename T,typename T2>
void test(int n,int q,T lim){
  std::vector<Point<T>>a(n);
  for(int i=0;i<n;i++){
    a[i].x=Random::range(-lim,lim+1);
    a[i].y=Random::range(-lim,lim+1);
  }
  TwinRangeAffineRangeMin<T,T2>seg(a);
  while(q--){
    int t=Random::range(6);
    auto [l,r]=Random::distinct(n+1);
    T x=Random::range(-lim,lim+1);
    if(t==0){
      seg.apply(l,r,0,0,x,0,1,0);
      for(int i=l;i<r;i++)a[i].x=x;
    }
    else if(t==1){
      seg.apply(l,r,1,0,0,0,0,x);
      for(int i=l;i<r;i++)a[i].y=x;
    }
    else if(t==2){
      seg.apply(l,r,1,0,x,0,1,0);
      for(int i=l;i<r;i++)a[i].x+=x;
    }
    else if(t==3){
      seg.apply(l,r,1,0,0,0,1,x);
      for(int i=l;i<r;i++)a[i].y+=x;
    }
    else if(t==4){
      seg.apply(l,r,1,0,0,x,1,0);
      for(int i=l;i<r;i++)a[i].y+=a[i].x*x;
    }
    else if(t==5){
      auto [ans,idx]=seg.min(l,r);
      T naive=std::numeric_limits<T>::max();
      for(int i=l;i<r;i++)if(naive>a[i].y)naive=a[i].y;
      assert(ans.y==naive);
      assert(a[idx]==ans);
    }
  }
}
template<typename T,typename T2>
void test2(int n,int q,T lim){
  std::vector<Point<T>>a(n);
  for(int i=0;i<n;i++){
    a[i].x=Random::range(-lim,lim+1);
    a[i].y=Random::range(-lim,lim+1);
  }
  TwinRangeAffineRangeMin<T,T2>seg(a);
  while(q--){
    int t=Random::range(4);
    auto [l,r]=Random::distinct(n+1);
    T x=Random::range(-lim,lim+1);
    if(t==0){
      seg.apply(l,r,1,0,x,0,1,0);
      for(int i=l;i<r;i++)a[i].x+=x;
    }
    else if(t==1){
      seg.apply(l,r,1,0,0,0,1,x);
      for(int i=l;i<r;i++)a[i].y+=x;
    }
    else if(t==2){
      seg.apply(l,r,1,0,0,x,1,0);
      for(int i=l;i<r;i++)a[i].y+=a[i].x*x;
    }
    else if(t==3){
      auto [ans,idx]=seg.min(l,r);
      T naive=std::numeric_limits<T>::max();
      for(int i=l;i<r;i++)if(naive>a[i].y)naive=a[i].y;
      assert(ans.y==naive);
      assert(a[idx]==ans);
    }
  }
}
int main(){
  for(int n=1;n<=500;n++){
    for(int t=0;t<10;t++){
      test<int,int>(n,100,10);
      test<long long,__int128_t>(n,100,10000000);
      test2<int,int>(n,100,10);
      test2<long long,__int128_t>(n,100,10000000);
    }
  }
  int a,b;
  std::cin>>a>>b;
  std::cout<<a+b<<std::endl;
}