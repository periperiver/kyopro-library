#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "geo/sweep_by_angle.hpp"
#include "random/generator.hpp"
#include<iostream>
#include<algorithm>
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
std::vector<Point<T>>many_same(int n,T lim){
  std::vector<Point<T>>res;
  while((int)res.size()<n){
    int c=Random::range(1,10);
    Point<T>p;
    p.x=Random::range(-lim,lim+1);
    p.y=Random::range(-lim,lim+1);
    c=std::min(c,n-(int)res.size());
    while(c--)res.push_back(p);
  }
  std::shuffle(res.begin(),res.end(),Random::mt);
  return res;
}
namespace abc344g_impl{
template<typename T>
std::vector<int>solve(std::vector<Point<T>>a,std::vector<Point<T>>b){
  for(Point<T>&p:a)p.x=-p.x;
  std::sort(a.begin(),a.end());
  std::vector<Point<T>>c(b.size());
  for(int i=0;i<(int)b.size();i++)c[i]=Point<T>(b[i].x,1);
  std::vector<int>res(b.size());
  std::vector<int>ord=sweep_by_angle(a);
  int ptr=0;
  for(int i:arg_sort(c)){
    Point<T>now=c[i];
    while(ptr<(int)ord.size()){
      int j=ord[ptr];
      if(dot(now,a[j])>dot(now,a[j+1])){
        std::swap(a[j],a[j+1]);
        ptr++;
      }
      else break;
    }
    int ok=a.size(),ng=-1;
    while(ok-ng>1){
      int mid=(ok+ng)/2;
      if(dot(a[mid],now)>=b[i].y)ok=mid;
      else ng=mid;
    }
    res[i]=a.size()-ok;
  }
  return res;
}
template<typename T>
std::vector<int>naive(std::vector<Point<T>>a,std::vector<Point<T>>b){
  std::vector<int>res(b.size());
  for(int i=0;i<(int)b.size();i++){
    for(Point<T>p:a)res[i]+=p.y>=p.x*b[i].x+b[i].y;
  }
  return res;
}
template<typename T>
void abc344g(std::vector<Point<T>>a,std::vector<Point<T>>b){
  assert(solve(a,b)==naive(a,b));
}
}
using abc344g_impl::abc344g;
int main(){
  for(int n=1;n<=50;n++){
    for(int q:{1,2,10,100,200,500}){
      for(int t=0;t<10;t++){
        {
          std::vector<Point<int>>a=gen<int>(n,10);
          std::vector<Point<int>>b=gen<int>(q,10);
          abc344g(a,b);
        }
        {
          std::vector<Point<long long>>a=gen<long long>(n,1000000000);
          std::vector<Point<long long>>b=gen<long long>(q,1000000000);
          abc344g(a,b);
        }
        {
          std::vector<Point<long long>>a=many_same<long long>(n,1000000000);
          std::vector<Point<long long>>b=gen<long long>(q,1000000000);
          abc344g(a,b);
        }
      }
    }
  }
  int a,b;
  std::cin>>a>>b;
  std::cout<<a+b<<std::endl;
}