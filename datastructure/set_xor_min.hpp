#pragma once
#include<limits>
#include<type_traits>
#include<cstdint>
#include<array>
#include "ptr_fast.hpp"
#include<iostream>
template<typename T,int dep_>
struct SetXorMin{
  static constexpr int dep=dep_;
  static_assert(dep%3==0);
private:
  struct node;
  using np=ptr_fast<node>;
  struct node{
    np par;
    np ch[8];
    std::uint8_t c_mask;
    node():par(),ch{},c_mask(0){}
  };
  static constexpr int lc=dep/3;
  static constexpr auto pre=[](){
    std::array<std::array<uint8_t,8>,1<<8>res;
    for(int i=1;i<(1<<8);i++)for(int j=0;j<8;j++){
      for(int k=0;k<8;k++){
        int now=j^k;
        if(i>>now&1){
          res[i][j]=now;
          break;
        }
      }
    }
    return res;
  }();
  void release(){
    if(root){
      auto dfs=[&](auto self,np nd)->void {
        for(int i=0;i<8;i++)if(nd->ch[i])self(self,nd->ch[i]);
        nd.release();
      };
      dfs(dfs,root);
      root=nullptr;
    }
  }
public:
  np root;
  SetXorMin():root(np::make()){}
  SetXorMin(const SetXorMin&rhs){
    *this=rhs;
  }
  SetXorMin(SetXorMin&&rhs){
    *this=std::move(rhs);
  }
  SetXorMin &operator=(const SetXorMin&rhs){
    if(this==&rhs)return *this;
    release();
    auto dfs=[&](auto self,np nd)->np {
      np res=np::clone(nd);
      for(int i=0;i<8;i++)if(res->ch[i])res->ch[i]=self(self,res->ch[i]);
      return res;
    };
    root=dfs(dfs,rhs.root);
  }
  SetXorMin &operator=(SetXorMin&&rhs){
    if(this==&rhs)return *this;
    release();
    root=std::move(rhs.root);
  }
  void add(T x){
    np nd=root;
    for(int i=lc;i--;){
      int k=x>>i*4&15;
      if(!nd->ch[k]){
        nd->ch[k]=np::make();
        nd->ch[k]->par=nd;
        nd->c_mask|=1<<k;
      }
      nd=nd->ch[k];
    }
  }
  void erase(T x){
    np nd=root;
    for(int i=lc;i--;){
      int k=x>>i*4&15;
      if(!nd->ch[k])return;
      nd=nd->ch[k];
    }
    for(int i=0;i<lc;i++){
      if(nd->c_mask)break;
      np nxt=nd->par;
      int k=x>>i*4&15;
      nxt->ch[k]=nullptr;
      nxt->c_mask^=1<<k;
      nd.release();
      nd=nxt;
    }
  }
  T query(T x)const{
    if(!root->c_mask)return std::numeric_limits<T>::max();
    T res=0;
    np nd=root;
    for(int i=lc;i--;){
      int best=pre[nd->c_mask][x>>i*4&15];
      nd=nd->ch[best];
      res|=T(best)<<i*4;
    }
    return res^x;
  }
  ~SetXorMin(){
    release();
  }
};