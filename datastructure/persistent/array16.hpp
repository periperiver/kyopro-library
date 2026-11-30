#pragma once
#include<vector>
#include<array>
#include<cassert>
#include "../shared_ptr_fast.hpp"
template<typename T>
struct PersistentArray16{
private:
  struct node;
  using np=shared_ptr_fast<node>;
  struct node{
    std::array<np,16>ch;
    T dat;
    node():dat(){}
  };
  int n;
  np root;
public:
  PersistentArray16():n(0),root(){}
  explicit PersistentArray16(std::vector<T>init):n(init.size()),root(np::make()){
    for(int i=0;i<n;i++){
      np nd=root;
      for(int x=i;x>0;x=(x-1)>>4){
        if(!nd->ch[(x-1)&15]){
          nd->ch[(x-1)&15]=np::make();
        }
        nd=nd->ch[(x-1)&15];
      }
      nd->dat=init[i];
    }
  }
  PersistentArray16(int n,T init):PersistentArray16(std::vector<T>(n,init)){}
  T get(int i)const{
    assert(0<=i&&i<n);
    np nd=root;
    while(i>0){
      nd=nd->ch[(i-1)&15];
      i=(i-1)>>4;;
    }
    return nd->dat;
  }
  [[nodiscard]]PersistentArray16 set(int i,T v){
    assert(0<=i&&i<n);
    np nroot=np::make();
    np ndpre=root;
    np ndnxt=nroot;
    while(i>0){
      ndnxt->ch=ndpre->ch;
      ndnxt->dat=ndpre->dat;
      int ni=(i-1)&15;
      ndnxt->ch[ni]=np::make();
      ndpre=ndpre->ch[ni];
      ndnxt=ndnxt->ch[ni];
      i=(i-1)>>4;
    }
    ndnxt->ch=ndpre->ch;
    ndnxt->dat=v;
    PersistentArray16 res;
    res.n=n;
    res.root=std::move(nroot);
    return res;
  }
  static void clear(){np::clear();}
};