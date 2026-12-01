#pragma once
#include<iostream>
#include<string>
#include<cassert>
#include "../shared_ptr_fast.hpp"
#include "weight_balanced_tree.hpp"
template<typename T>
struct PersistentString{
private:
  struct node;
  using np=shared_ptr_fast<node>;
  struct internal{
    np left,right;
    internal(){}
    internal(np left,np right):left(left),right(right){}
  };
  struct node{
    using np=shared_ptr_fast<node>;
    union{
      internal i;
      T v;
    };
    std::size_t sz;
    node(){}
    node(T v):v(v),sz(1){}
    static np get_left(np nd){
      if(nd->sz==1)return nullptr;
      else return nd->i.left;
    }
    static np get_right(np nd){
      if(nd->sz==1)return nullptr;
      else return nd->i.right;
    }
    template<int need=3>
    static std::pair<np,np>push(np nd){
      return std::make_pair(nd->i.left,nd->i.right);
    }
    static np update(np lnd,np rnd){
      np res=np::make();
      new(&res->i) internal(lnd,rnd);
      res->sz=lnd->sz+rnd->sz;
      return res;
    }
    static np single(T v){return np::make(v);}
    static np clone(np nd){
      np res=np::make();
      if(nd->sz==std::size_t(1)){
        res->sz=1;
        new(&res->v) T(nd->v);
      }
      else{
        res->sz=nd->sz;
        new(&res->i) internal(nd->i);
      }
      return res;
    }
    ~node(){
      if(sz>std::size_t(1))i.~internal();
      else v.~T();
    }
  };
  PersistentWeightBalancedTree<node>s;
public:
  PersistentString(){}
  PersistentString(T v):s(v){}
  PersistentString(std::vector<T>a):s(std::move(a)){}
  PersistentString(std::string a):s([](std::string a){
    std::vector<T>res(a.size());
    for(int i=0;i<(int)a.size();i++)res[i]=a[i];
    return res;
  }(a)){}
  inline T operator[](std::size_t k)const{return s.get(k)->v;}
  [[nodiscard]]PersistentString set(std::size_t k,T v)const{
    PersistentString res;
    res.s=s.set(k,v);
    return res;
  }
  PersistentString operator+(PersistentString rhs){
    PersistentString res;
    res.s=s.merge(rhs.s);
    return res;
  }
  [[nodiscard]]std::pair<PersistentString,PersistentString>split(std::size_t k)const{
    PersistentString lres,rres;
    std::tie(lres.s,rres.s)=s.split(k);
    return std::make_pair(lres,rres);
  }
  [[nodiscard]]PersistentString range(std::size_t l,std::size_t r)const{
    assert(l<=r&&r<=size());
    PersistentString res;
    res.s=s.template split<2>(l).second.template split<1>(r-l).first;
    return res;
  }
  std::size_t size()const{return s.size();}
  friend std::ostream &operator<<(std::ostream&os,const PersistentString&rhs){
    np nd=rhs.s.get_root();
    if(!nd)return os;
    auto dfs=[&](auto self,np nd)->void {
      if(nd->sz==std::size_t(1))os<<nd->v;
      else self(self,nd->i.left),self(self,nd->i.right);
    };
    dfs(dfs,nd);
    return os;
  }
  static void clear(){np::clear();}
};