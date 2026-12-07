#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "string/rolling_hash.hpp"
#include "random/generator.hpp"
std::string gen(int n,int lim){
  std::string res;
  for(int i=0;i<n;i++)res='a'+Random::range(lim);
  return res;
}
void test(std::string s,int q,int repeat){
  std::string t;
  for(int i=0;i<repeat;i++)t+=s;
  RollingHash rs(s),rt(t);
  while(q--){
    auto [l,r]=Random::distinct(s.size()*repeat+1);
    assert(rs.get_repeated(l,r)==rt.get(l,r));
  }
}
int main(){
  for(int n=1;n<=20;n++){
    for(int t=0;t<100;t++){
      test(gen(n,2),1000,50);
      test(gen(n,10),1000,50);
      test(gen(n,26),1000,50);
    }
  }
  int a,b;
  std::cin>>a>>b;
  std::cout<<a+b<<std::endl;
}