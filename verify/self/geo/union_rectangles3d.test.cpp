#define PROBLEM "https://judge.yosupo.jp/problem/aplusb"
#include "geo/union_rectangles3d.hpp"
#include "random/generator.hpp"
#include<cassert>
#include "io.hpp"
template<typename T,typename T3>
T3 naive(std::vector<std::tuple<T,T,T,T,T,T>>a){
  std::vector<T>x,y,z;
  for(auto [lx,rx,ly,ry,lz,rz]:a){
    x.push_back(lx),x.push_back(rx);
    y.push_back(ly),y.push_back(ry);
    z.push_back(lz),z.push_back(rz);
  }
  auto uniq=[](std::vector<T>&v){
    std::sort(v.begin(),v.end());
    v.erase(std::unique(v.begin(),v.end()),v.end());
  };
  auto fkey=[](const std::vector<T>&v,T k){
    return std::lower_bound(v.begin(),v.end(),k)-v.begin();
  };
  uniq(x),uniq(y),uniq(z);
  std::vector<std::vector<std::vector<int>>>imos(x.size(),std::vector<std::vector<int>>(y.size(),std::vector<int>(z.size())));
  for(auto [lx,rx,ly,ry,lz,rz]:a){
    lx=fkey(x,lx),rx=fkey(x,rx);
    ly=fkey(y,ly),ry=fkey(y,ry);
    lz=fkey(z,lz),rz=fkey(z,rz);
    imos[lx][ly][lz]++;
    imos[lx][ly][rz]--;
    imos[lx][ry][lz]--;
    imos[lx][ry][rz]++;
    imos[rx][ly][lz]--;
    imos[rx][ly][rz]++;
    imos[rx][ry][lz]++;
    imos[rx][ry][rz]--;
  }
  for(int i=0;i<(int)x.size();i++)for(int j=0;j<(int)y.size();j++)for(int k=0;k<(int)z.size();k++)if(k+1<(int)z.size())imos[i][j][k+1]+=imos[i][j][k];
  for(int i=0;i<(int)x.size();i++)for(int j=0;j<(int)y.size();j++)for(int k=0;k<(int)z.size();k++)if(j+1<(int)y.size())imos[i][j+1][k]+=imos[i][j][k];
  for(int i=0;i<(int)x.size();i++)for(int j=0;j<(int)y.size();j++)for(int k=0;k<(int)z.size();k++)if(i+1<(int)x.size())imos[i+1][j][k]+=imos[i][j][k];
  T3 res=0;
  for(int i=0;i<(int)x.size()-1;i++)for(int j=0;j<(int)y.size()-1;j++)for(int k=0;k<(int)z.size()-1;k++)if(imos[i][j][k]){
    T3 now=1;
    now*=x[i+1]-x[i];
    now*=y[j+1]-y[j];
    now*=z[k+1]-z[k];
    res+=now;
  }
  return res;
}
template<typename T>
std::pair<T,T>gen_single(T lim){
  T l,r;
  do{
    l=Random::range(lim);
    r=Random::range(lim);
  }while(l==r);
  if(l>r)std::swap(l,r);
  return std::make_pair(l,r);
}
template<typename T>
std::vector<std::tuple<T,T,T,T,T,T>>gen(int n,T lim){
  std::vector<std::tuple<T,T,T,T,T,T>>res(n);
  for(auto&[lx,rx,ly,ry,lz,rz]:res){
    std::tie(lx,rx)=gen_single(lim);
    std::tie(ly,ry)=gen_single(lim);
    std::tie(lz,rz)=gen_single(lim);
  }
  return res;
}
template<typename T,typename T3>
void test(std::vector<std::tuple<T,T,T,T,T,T>>a){
  assert((union_rectangles3d<T,T3>(a)==naive<T,T3>(a)));
}
int main(){
  for(int n=1;n<=40;n++){
    for(int lim:{5,10,100,1000}){
      test<int,int>(gen(n,lim));
    }
    test<int,long long>(gen(n,1000000));
    test<long long,__int128_t>(gen<long long>(n,1000000000000));
  }
  int a,b;
  std::cin>>a>>b;
  std::cout<<a+b<<std::endl;
}