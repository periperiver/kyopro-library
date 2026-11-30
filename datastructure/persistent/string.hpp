#pragma once
#include<iostream>
#include<cassert>
#include "../memory_pool.hpp"
template<typename T=char>
struct PersistentString{
private:
  static constexpr unsigned rmask=1<<31;
  struct node{
    int left,right;
    T val;
    unsigned count;
    std::size_t sz;
    node():left(-1),right(-1),val(),count(0){}
    node(int left,int right,T val):left(left),right(right),val(val),count(0){}
  };
  int root;
  static MemoryPool<node>mp;
  static int merge(int lnd,int rnd){
  }
  static std::pair<int,int>split(int nd,std::size_t k){

  }
  static void deallocate_rec(int nd){
    node*ptr=mp[nd];
    if(ptr->left!=-1){
      if(--mp[ptr->left]*2==0)deallocate_rec(ptr->left);
    }
    if(ptr->right!=-1){
      if(--mp[ptr->right]*2==0)deallocate_rec(ptr->right);
    }
    mp.deallocate(ptr);
  }
  static int reversed(int nd){
    if(nd==-1)return -1;
    node*ptr=mp[nd];
    if(ptr->left==-1&&ptr->right==-1)return ptr;
    node*res=mp.allocate(ptr->right,ptr->left,ptr->val);
    res->count=(ptr->count&rmask)^rmask;
    if(res->left!=-1)mp[res->left]->count++;
    if(res->right!=-1)mp[res->right]->count++;
    return res;
  }
  static std::pair<int,int>push(int nd){
    if(mp[nd]->count&rmask){
      return std::make_pair(reversed(mp[nd]->right),reversed(mp[nd]->left));
    }
    else return std::make_pair(mp[nd]->left,mp[nd]->right);
  }
  int update(int lnd,int rnd){
    int res=mp.allocate(lnd,rnd,T());
    if(lnd!=-1)mp[lnd]->count++;
    if(rnd!=-1)mp[rnd]->count++;
    return res;
  }
public:
  PersistentString():root(nullptr){}
  PersistentString(const PersistentString&s):root(s.root){if(root!=-1)mp[root]->count++;}
  PersistentString(PersistentString&&s):root(s.root){s.root=-1;}
  PersistentString &operator=(const PersistentString&s){
    if(root!=-1){
      mp[root]->count--;
      if(--mp[root]->count*2==0)deallocate_rec(root);
    }
    root=s.root;
    mp[root]->count++;
  }
  PersistentString &operator=(PersistentString&&s){
    root=s.root;
    s.root=-1;
  }
  T operator[](std::size_t k)const{
    assert(0<=k&&k<size());
    int nd=root;
    while(k){
      std::size_t lsz=nd->left==-1?0:mp[nd->left]->sz;
      if(k<lsz)nd=mp[nd->left];
      else k-=lsz,nd=mp[nd->right];
    }
    return mp[nd]->val;
  }
  [[nodiscard]]PersistentString set(std::size_t k,T v)const{

  }
  [[nodiscard]]PersistentString reverse()const{
    if(size()<=std::size_t(1))return *this;

  }
  [[nodiscard]]friend PersistentString operator+(PersistentString lhs,PersistentString rhs){
    PersistentString res;
    res.root=merge(lhs.root,rhs.root);
    return res;
  }
  PersistentString& operator+=(PersistentString rhs){return *this=*this+rhs;}
  [[nodiscard]]std::pair<PersistentString,PersistentString>split(std::size_t k)const{
    assert(0<=k&&k<=size());
    auto [lnd,rnd]=split(root,k);
    PersistentString lres,rres;
    lres.root=lnd;
    rres.root=rnd;
    return std::make_pair(lres,rres);
  }
  [[nodiscard]]PersistentString range(std::size_t l,std::size_t r)const{
    assert(0<=l&&l<=r&&r<=size());
    return split(l).second.split(r-l).first;
  }
  std::size_t size()const{return root!=-1?mp[root]->sz:0;}
  friend std::ostream &operator<<(std::ostream&os,PersistentString rhs){
    if(rhs.size()==std::size_t(0))return os;
    auto dfs=[&](auto self,int nd)->void {
      node*ptr=mp[nd];
      if(ptr->sz==std::size_t(1))os<<ptr->val;
      else{
        self(self,ptr->left);
        self(self,ptr->right);
      }
    };
    dfs(dfs,rhs.root);
  }
};