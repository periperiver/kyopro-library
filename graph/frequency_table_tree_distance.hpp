#pragma once
#include "datastructure/csr_array.hpp"
#include "tree_base.hpp"
#include "../convolution/ntt.hpp"
#include "../math/modint.hpp"
#include "../math/crt2.hpp"
#include "../other/count_sort.hpp"
#include "io.hpp"
namespace frequency_table_tree_distance_impl{
void add(std::vector<int>&a,const auto&b,int s){
  if((int)a.size()<(int)b.size()+s)a.resize(b.size()+s);
  for(int i=std::max(0,-s);i<(int)b.size();i++)a[i+s]+=b[i];
}
struct Front{
  csr_array<int>pos,bit;
  Front(const std::vector<int>&a){
    pos.alloc_by_size(a);
    std::vector<int>cnt(a.size());
    for(int i=0;i<(int)a.size();i++){
      for(int j=0;j<a[i];j++){
        pos[i][j]=cnt[i+j]++;
      }
    }
    bit.alloc_by_size(cnt);
  }
  int query(int i,int j)const{
    int res=0,r=pos[i][j]+1;
    auto s=bit[i+j];
    while(r){
      res+=s[r-1];
      r-=r&-r;
    }
    return res;
  }
  void add(int i,int j,int v){
    int p=pos[i][j];
    auto s=bit[i+j];
    while(p<s.size()){
      s[p]+=v;
      p+=(p+1)&-(p+1);
    }
  }
};
struct Back{
  csr_array<int>pos,bit;
  Back(const std::vector<int>&a){
    pos.alloc_by_size(a);
    std::vector<int>cnt([&](){
      int res=0;
      for(int i=0;i<(int)a.size();i++){
        int v=a.size()-i-1+a[i];
        if(res<v)res=v;
      }
      return res;
    }());
    for(int i=(int)a.size()-1;i>=0;i--){
      for(int j=0;j<a[i];j++){
        pos[i][j]=cnt[a.size()-i-1+j]++;
      }
    }
    bit.alloc_by_size(cnt);
  }
  int query(int i,int j)const{
    int res=0,r=pos[i][j]+1;
    auto s=bit[pos.size()-i-1+j];
    while(r){
      res+=s[r-1];
      r-=r&-r;
    }
    return res;
  }
  void add(int i,int j,int v){
    int p=pos[i][j];
    auto s=bit[pos.size()-i-1+j];
    while(p<s.size()){
      s[p]+=v;
      p+=(p+1)&-(p+1);
    }
  }
};
template<typename T>
std::vector<long long>frequency_table_tree_distance(Tree<T>t){
  using mint1=modint<998244353>;
  using mint2=modint<167772161>;
  assert(!t.is_directed());
  int n=t.size();
  t.remove_parent();
  std::vector<int>bfs=t.rbfs_order();
  std::vector<int>dep(n),heavy(n);
  for(int x:bfs){
    heavy[x]=-1;
    for(const Edge<T>&e:t[x]){
      if(dep[x]<dep[e.to]+1){
        dep[x]=dep[e.to]+1;
        heavy[x]=e.to;
      }
    }
  }
  std::vector<long long>res(n);
  csr_array<int>f;
  f.alloc_by_size([&](){
    std::vector<int>res(n);
    for(int i=0;i<n;i++){
      if(i==0||heavy[t.parent(i)]!=i){
        res[i]=dep[i]+1;
      }
      else{
        res[i]=1;
        for(const Edge<T>&e:t[i])if(heavy[i]!=e.to){
          if(res[i]<dep[e.to]+2)res[i]=dep[e.to]+2;
        }
      }
    }
    return res;
  }());
  std::vector<int>psize(n);
  auto mul_add=[&](auto a,auto b,int s,int coef)->void {
    int sa=std::reduce(a.begin(),a.end());
    int sb=std::reduce(b.begin(),b.end());
    int sza=a.size(),szb=b.size();
    while(sza>0&&a[sza-1]==0)sza--;
    while(szb>0&&b[szb-1]==0)szb--;
    if(std::min(sza,szb)<60){
      for(int i=0;i<sza;i++)for(int j=0;j<szb;j++){
        int k=i+j+s;
        if(0<=k&&k<n)res[k]+=(long long)a[i]*b[j]*coef;
      }
      return;
    }
    if(sa<=mint1::mod()/sb){
      std::vector<mint1>a1(sza),b1(szb);
      for(int i=0;i<sza;i++)a1[i]=mint1::raw(a[i]);
      for(int i=0;i<szb;i++)b1[i]=mint1::raw(b[i]);
      a1=ntt_convolution(a1,b1);
      for(int i=0;i<(int)a1.size();i++){
        int j=i+s;
        if(0<=j&&j<n)res[j]+=a1[i].val()*coef;
      }
    }
    else{
      std::vector<mint1>a1(sza),b1(szb);
      std::vector<mint2>a2(sza),b2(szb);
      for(int i=0;i<sza;i++)a1[i]=mint1::raw(a[i]),a2[i]=mint2::raw(a[i]);
      for(int i=0;i<szb;i++)b1[i]=mint1::raw(b[i]),b2[i]=mint2::raw(b[i]);
      a1=ntt_convolution(a1,b1);
      a2=ntt_convolution(a2,b2);
      for(int i=0;i<(int)a1.size();i++){
        int j=i+s;
        if(0<=j&&j<n)res[j]+=(long long)crt2<mint2::mod(),mint1::mod()>(a2[i].val(),a1[i].val())*coef;
      }
    }
  };
  auto square_add=[&](auto a,int s,int coef)->void {
    int sa=std::reduce(a.begin(),a.end());
    int sza=a.size();
    while(sza>0&&a[sza-1]==0)sza--;
    if(sza<60){
      for(int i=0;i<sza;i++)for(int j=0;j<sza;j++){
        int k=i+j+s;
        if(0<=k&&k<n)res[k]+=(long long)a[i]*a[j]*coef;
      }
      return;
    }
    if(sa<=mint1::mod()/sa){
      std::vector<mint1>a1(ceil_pow2(sza*2-1));
      for(int i=0;i<sza;i++)a1[i]=mint1::raw(a[i]);
      dft(a1);
      for(int i=0;i<(int)a1.size();i++)a1[i]*=a1[i];
      idft(a1);
      mint1 inv=mint1(a1.size()).inv();
      for(int i=0;i<sza*2-1;i++){
        int j=i+s;
        if(0<=j&&j<n)res[j]+=(a1[i]*inv).val()*coef;
      }
    }
    else{
      std::vector<mint1>a1(ceil_pow2(sza*2-1));
      std::vector<mint2>a2(ceil_pow2(sza*2-1));
      for(int i=0;i<sza;i++)a1[i]=mint1::raw(a[i]),a2[i]=mint2::raw(a[i]);
      dft(a1),dft(a2);
      for(int i=0;i<(int)a1.size();i++)a1[i]*=a1[i],a2[i]*=a2[i];
      idft(a1),idft(a2);
      mint1 inv1=mint1(a1.size()).inv();
      mint2 inv2=mint2(a2.size()).inv();
      for(int i=0;i<sza*2-1;i++){
        int j=i+s;
        if(0<=j&&j<n)res[j]+=(long long)crt2<mint2::mod(),mint1::mod()>((a2[i]*inv2).val(),(a1[i]*inv1).val())*coef;
      }
    }
  };
  for(int x:bfs)if(x==0||heavy[t.parent(x)]!=x){
    int d=dep[x]+1;
    if(d<10){
      std::vector<int>buf(d*2-1);
      auto C=buf.begin()+d-1;
      for(int i=0,y=x;y!=-1;i++,y=heavy[y]){
        for(int k=-(d-1);k<=d-1;k++)if(C[k]){
          res[i+k]+=C[k]*2;
        }
        C[-i]++;
        f[x][i]++;
        for(const Edge<T>&e:t[y]){
          for(int j=0;j<f[e.to].size();j++){
            for(int k=-(d-1);k<=d-1;k++)if(C[k]){
              int cnt=f[e.to][j]*C[k];
              res[i+j+1+k]+=cnt*2;
            }
          }
          for(int j=0;j<f[e.to].size();j++){
            C[j+1-i]+=f[e.to][j];
            f[x][i+j+1]+=f[e.to][j];
          }
        }
      }
      res[0]+=d;
      continue;
    }
    std::vector<int>path;
    for(int y=x;y!=-1;y=heavy[y]){
      path.push_back(y);
      for(const Edge<T>&e:t[y])if(e.to!=heavy[y]){
        for(int j=0;j<f[e.to].size();j++)f[y][j+1]+=f[e.to][j];
        square_add(f[e.to],2,-1);
      }
      f[y][0]++;
      square_add(f[y],0,-1);
      if(x==y){
        psize[y]=1;
        for(const Edge<T>&e:t[y])if(heavy[y]!=e.to){
          if(psize[y]<dep[e.to]+2)psize[y]=dep[e.to]+2;
        }
      }
      else psize[y]=f[y].size();
    }
    std::vector<int>g,h;
    for(int i=0;i<d;i++){
      add(g,f[path[i]],d-i-1);
      add(h,f[path[i]],i);
    }
    mul_add(g,h,-d+1,2);
    std::vector<int>len(d);
    for(int i=0;i<d;i++)len[i]=psize[path[i]];
    Front fr(len);
    Back ba(len);
    for(int i:count_sort(d,d+1,[&](int j){return psize[path[j]];})){
      int deg=psize[path[i]];
      std::vector<int>a(deg*2);
      for(int j=0;j<deg*2-1;j++){
        if(j-deg+1>=0)a[j]+=fr.query(i,j-deg+1);
        else if(i+j-deg+1>=0)a[j]+=fr.query(i+j-deg+1,0);
        if(j-deg+1>=0)a[j]+=ba.query(i,j-deg+1);
        else if(i-(j-deg+1)<d)a[j]+=ba.query(i-(j-deg+1),0);
      }
      for(int j=0;j<deg;j++)fr.add(i,j,f[path[i]][j]),ba.add(i,j,f[path[i]][j]);
      mul_add(a,f[path[i]],-deg+1,-2);
    }
    for(int j=1;j<d;j++)for(int k=0;k<psize[path[j]];k++){
      f[x][j+k]+=f[path[j]][k];
    }
  }
  for(int i=1;i<n;i++)res[i]/=2;
  return res;
}
}
using frequency_table_tree_distance_impl::frequency_table_tree_distance;