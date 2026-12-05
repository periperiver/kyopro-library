#pragma once
#include<vector>
#include<cassert>
namespace bitwise_transform_impl{
template<typename M,bool inv=false,bool superset=false,std::size_t n>
void bitwise_transform_rec(typename M::S*a){
  using T=typename M::S;
  static constexpr int m=n/2;
  if constexpr(n>=2){
    bitwise_transform_rec<M,inv,superset,m>(a);
    bitwise_transform_rec<M,inv,superset,m>(a+m);
    for(int i=0;i<m;i++){
      if constexpr(superset){
        if constexpr(inv)a[i]=M::op(a[i],M::inverse(a[i+m]));
        else a[i]=M::op(a[i],a[i+m]);
      }
      else{
        if constexpr(inv)a[i+m]=M::op(M::inverse(a[i]),a[i+m]);
        else a[i+m]=M::op(a[i],a[i+m]);
      }
    }
  }
}
template<typename M,bool inv=false,bool superset=false,std::size_t n=(1<<24)>
void bitwise_transform(std::vector<typename M::S>&a){
  if(a.size()<n)bitwise_transform<M,inv,superset,n/2>(a);
  else{
    assert(a.size()==n);
    bitwise_transform_rec<M,inv,superset,n>(a.data());
  }
}
}
using bitwise_transform_impl::bitwise_transform;