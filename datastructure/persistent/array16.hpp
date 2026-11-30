#pragma once
#include<vector>
#include<array>
#include<cassert>
#include "../memory_pool.hpp"
template<typename T>
struct PersistentArray16{
private:
  struct node{
    std::array<int,16>ch;
    T dat;
    node():dat(){
      ch.fill(-1);
    }
  };
  int n,root;
  static MemoryPool<node>mp;
public:
  PersistentArray16():n(0),root(-1){}
  explicit PersistentArray16(std::vector<T>init):n(init.size()),root(mp.size()){
    mp.allocate();
    for(int i=0;i<n;i++){
      int id=root;
      for(int x=i;x>0;x=(x-1)>>4){
        node*nd=mp[id];
        if(nd->ch[(x-1)&15]==-1){
          nd->ch[(x-1)&15]=mp.size();
          mp.allocate();
        }
        id=nd->ch[(x-1)&15];
      }
      mp[id]->dat=init[i];
    }
  }
  PersistentArray16(int n,T init):PersistentArray16(std::vector<T>(n,init)){}
  T get(int i)const{
    assert(0<=i&&i<n);
    int id=root;
    while(i>0){
      id=mp[id]->ch[(i-1)&15];
      i=(i-1)>>4;
    }
    return mp[id]->dat;
  }
  [[nodiscard]]PersistentArray16 set(int i,T v){
    assert(0<=i&&i<n);
    int nroot=mp.size();
    int ndpreid=root;
    int ndnxtid=nroot;
    mp.allocate();
    while(i>0){
      node*ndpre=mp[ndpreid];
      node*ndnxt=mp[ndnxtid];
      ndnxt->ch=ndpre->ch;
      ndnxt->dat=ndpre->dat;
      int ni=(i-1)&15;
      ndnxt->ch[ni]=mp.size();
      mp.allocate();
      ndpreid=ndpre->ch[ni];
      ndnxtid=ndnxt->ch[ni];
      i=(i-1)>>4;
    }
    node*ndpre=mp[ndpreid];
    node*ndnxt=mp[ndnxtid];
    ndnxt->ch=ndpre->ch;
    ndnxt->dat=v;
    PersistentArray16 res;
    res.n=n;
    res.root=nroot;
    return res;
  }
};
template<typename T>MemoryPool<typename PersistentArray16<T>::node> PersistentArray16<T>::mp;