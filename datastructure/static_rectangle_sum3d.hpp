#pragma once
#include "rectangle_query.hpp"
#include "bit.hpp"
#include<algorithm>
#include<cassert>
template<typename I,typename M>
std::vector<typename M::S>static_rectangle_sum3d(std::vector<std::tuple<I,I,I,typename M::S>>points,const std::vector<std::tuple<I,I,I,I,I,I>>&query){
  using S=typename M::S;
  int n=points.size(),q=query.size();
  RectangleQuery<I>rq([&](){
    std::vector<std::pair<I,I>>init(n);
    for(int i=0;i<n;i++){
      init[i]=std::make_pair(std::get<0>(points[i]),std::get<1>(points[i]));
    }
    return init;
  }());
  std::sort(points.begin(),points.end(),[](const std::tuple<I,I,I,S>&lhs,const std::tuple<I,I,I,S>&rhs){return std::get<2>(lhs)<std::get<2>(rhs);});
  struct Q{
    int i;
    I z,lx,rx,ly,ry;
    bool operator<(const Q&rhs)const{return z<rhs.z;}
  };
  std::vector<Q>query2;
  query2.reserve(q*2);
  int p=0;
  for(auto [lx,rx,ly,ry,lz,rz]:query){
    assert(lx<=rx);
    assert(ly<=ry);
    assert(lz<=rz);
    query2.push_back({~p,lz,lx,rx,ly,ry});
    query2.push_back({p,rz,lx,rx,ly,ry});
    p++;
  }
  std::sort(query2.begin(),query2.end());
  std::vector<S>res(q,M::e());
  BinaryIndexedTree<M>BIT(rq.size());
  p=0;
  for(auto [i,z,lx,rx,ly,ry]:query2){
    while(p<n){
      if(std::get<2>(points[p])<z){
        rq.get_vs(std::get<0>(points[p]),std::get<1>(points[p]),[&](int j){BIT.add(j,std::get<3>(points[p]));});
        p++;
      }
      else break;
    }
    S prod=M::e();
    rq.get_range(lx,rx,ly,ry,[&](int l,int r){prod=M::op(prod,BIT.sum(l,r));});
    if(i>=0)res[i]=M::op(res[i],prod);
    else res[~i]=M::op(res[~i],M::inverse(prod));
  }
  return res;
}