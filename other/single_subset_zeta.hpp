#pragma once
#include<vector>
template<typename M>
std::vector<typename M::S>single_subset_zeta(std::vector<typename M::S>a){
  using S=typename M::S;
  int n=a.size();
  std::vector<S>res(1<<n,M::e());
  for(int i=0;i<n;i++)res[1<<i]=a[i];
  for(int i=1;i<(1<<n);i++){
    int j=i&-i;
    if(i!=j)res[i]=M::op(res[i-j],res[j]);
  }
  return res;
}