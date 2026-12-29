#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "math/count_less_xor.hpp"
#include "random/generator.hpp"
#include<iostream>
#include "io.hpp"
template<typename T>
long long naive(std::vector<T>a,T k){
  long long ans=0;
  for(int i=0;i<(int)a.size();i++)for(int j=i+1;j<(int)a.size();j++){
    ans+=(a[i]^a[j])<=k;
  }
  return ans;
}
template<typename T>
std::vector<T>gen(int n,int lg){
  std::vector<T>res(n);
  for(int i=0;i<n;i++)res[i]=Random::range(T(1)<<lg);
  return res;
}
template<typename T>
void test(std::vector<T>a,T k){
  if(count_less_xor(a,k)!=naive(a,k))std::cerr<<a<<' '<<k<<' '<<count_less_xor(a,k)<<' '<<naive(a,k)<<std::endl;
  assert(count_less_xor(a,k)==naive(a,k));
}
int main(){
  for(int n=1;n<=100;n++){
    for(int t=0;t<10;t++){
      for(int lg:{1,2,3,4,5,10,30})test<int>(gen<int>(n,lg),Random::range(1<<lg));
      test<long long>(gen<long long>(n,60),Random::range(1ll<<60));
    }
  }
  test<int>(gen<int>(5000,30),Random::range(1<<30));
  test<long long>(gen<long long>(5000,60),Random::range(1ll<<60));
  int a,b;
  std::cin>>a>>b;
  std::cout<<a+b<<std::endl;
}