#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "math/cyclic_ternary_search.hpp"
#include "random/generator.hpp"
#include "geo/static_convex_hull.hpp"
#include<iostream>
#include<cassert>
template<typename T>
std::vector<Point<T>>gen(int n,T lim){
  std::vector<Point<T>>res(n);
  for(int i=0;i<n;i++){
    res[i].x=Random::range(-lim,lim+1);
    res[i].y=Random::range(-lim,lim+1);
  }
  return res;
}
template<typename T>
std::vector<Point<T>>circle(int n,T lim){
  std::vector<Point<T>>res(n);
  for(int i=0;i<n;i++){
    do{
      res[i].x=Random::range(-lim,lim+1);
      res[i].y=Random::range(-lim,lim+1);
    }while(res[i].norm()>lim*lim);
  }
  return res;
}
template<typename T>
std::vector<T>solve(std::vector<Point<T>>a,std::vector<Point<T>>b){
  std::vector<T>res;
  a=static_convex_hull(a);
  for(Point<T>p:b){
    res.push_back(cyclic_ternary_search(a.size(),[&](int i){return dot(p,a[i]);}).second);
  }
  return res;
}
template<typename T>
std::vector<T>naive(std::vector<Point<T>>a,std::vector<Point<T>>b){
  std::vector<T>res;
  for(Point<T>p:b){
    T now=std::numeric_limits<T>::max();
    for(Point<T>q:a){
      T d=dot(p,q);
      if(now>d)now=d;
    }
    res.push_back(now);
  }
  return res;
}
template<typename T>
void test(std::vector<Point<T>>a,std::vector<Point<T>>b){
  assert(solve(a,b)==naive(a,b));
}
int main(){
  for(int n=1;n<=200;n++){
    for(int q:{1,2,10,100}){
      for(int t=0;t<10;t++){
        test(gen<int>(n,10),gen<int>(q,10));
        test(gen<int>(n,1000),gen<int>(q,1000));
        test(gen<long long>(n,1000000000),gen<long long>(q,1000000000));
        test(circle<int>(n,10),gen<int>(q,10));
        test(circle<int>(n,1000),gen<int>(q,1000));
        test(circle<long long>(n,1000000000),gen<long long>(q,1000000000));
      }
    }
  }
  for(int n:{1000,5000,10000}){
    for(int t=0;t<10;t++){
      int q=100;
      test(gen<int>(n,10),gen<int>(q,10));
      test(gen<int>(n,1000),gen<int>(q,1000));
      test(gen<long long>(n,1000000000),gen<long long>(q,1000000000));
      test(circle<int>(n,10),gen<int>(q,10));
      test(circle<int>(n,1000),gen<int>(q,1000));
      test(circle<long long>(n,1000000000),gen<long long>(q,1000000000));
    }
  }
  int a,b;
  std::cin>>a>>b;
  std::cout<<a+b<<std::endl;
}