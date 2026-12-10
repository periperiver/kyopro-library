#pragma once
#include<limits>
#include<cstdlib>
#include<cassert>
#include "../shared_ptr_fast.hpp"
template<typename T,int dep_=std::numeric_limits<T>::digits>
struct PersistentBinaryTrie{
  static constexpr int dep=dep_;
  struct node;
  using np=shared_ptr_fast<node>;
  struct node{
    np ch[2];
    int cnt;
    node():ch{},cnt(0){}
  };
  np root;
  [[nodiscard]]PersistentBinaryTrie insert(T x)const{
    PersistentBinaryTrie res;
    res.root=np::make();
    np old=this->root,nw=res.root;
    for(int i=dep-1;i>=0;i--){
      if(old)nw->ch[!(x>>i&1)]=old->ch[!(x>>i&1)];
      nw->cnt=(nw->ch[!(x>>i&1)]?nw->ch[!(x>>i&1)]->cnt:0)+(old&&old->ch[x>>i&1]?old->ch[x>>i&1]->cnt:0)+1;
      nw->ch[x>>i&1]=np::make();
      nw=nw->ch[x>>i&1];
      if(old)old=old->ch[x>>i&1];
    }
    nw->cnt=(old?old->cnt:0)+1;
    return res;
  }
  //一つ削除
  //存在しない場合は未定義
  [[nodiscard]]PersistentBinaryTrie erase(T x)const{
    PersistentBinaryTrie res;
    if(size()==1)return res;
    res.root=np::make();
    np old=this->root,nw=res.root;
    nw->cnt=old->cnt-1;
    for(int i=dep-1;i>=0;i--){
      int b=x>>i&1;
      nw->ch[!b]=old->ch[!b];
      if(old->ch[b]->cnt==1)break;
      nw->ch[b]=np::make();
      nw->ch[b]->cnt=old->ch[b]->cnt-1;
      old=old->ch[b];
      nw=nw->ch[b];
    }
    return res;
  }
  T xor_max(T x)const{
    T res=0;
    np nd=this->root;
    assert(nd);
    for(int i=dep-1;i>=0;i--){
      int b=x>>i&1;
      if(nd->ch[!b])nd=nd->ch[!b],res|=T(1)<<i;
      else nd=nd->ch[b];
    }
    return res;
  }
  T xor_min(T x){
    T res=0;
    np nd=this->root;
    assert(nd);
    for(int i=dep-1;i>=0;i--){
      int b=x>>i&1;
      if(nd->ch[b])nd=nd->ch[b];
      else nd=nd->ch[!b],res|=T(1)<<i;
    }
    return res;
  }
  int size()const{return root?root->cnt:0;}
  int count(T x)const{
    if(!root)return 0;
    np nd=root;
    for(int i=dep-1;i>=0;i--){
      int b=x>>i&1;
      if(nd->ch[b])nd=nd->ch[b];
      else return 0;
    }
    return nd->cnt;
  }
  static void clear(){np::clear();}
};