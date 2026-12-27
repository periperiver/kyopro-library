#pragma once
#include<iostream>
#include<vector>
#include<type_traits>
#include<limits>
#include "../math/util.hpp"
#include "../random/generator.hpp"
template<typename Key,typename Val>
struct HashMap{
  static_assert(!std::is_same_v<Val,bool>);
private:
  unsigned long long s;
  int n;
  Val def;
  std::vector<Key>key;
  std::vector<Val>value;
  std::vector<uint8_t>used;
  inline  int get_hash(const Key&key)const{
    return ((std::hash<Key>{}(key)+s)*11400714819323198485ull)>>(64-n);
  }
public:
  struct Iterator{
    HashMap&mp;
    int pos;
    Iterator(HashMap&mp,int p=0):mp(mp),pos(p){}
    Iterator operator++(){
      pos++;
      while(pos<(int)mp.used.size()&&!mp.used[pos])pos++;
      return *this;
    }
    std::pair<const Key&,Val&>operator*(){
      return {mp.key[pos],mp.value[pos]};
    }
    bool operator!=(Iterator rhs)const{return pos!=rhs.pos;}
  };
  HashMap(){}
  HashMap(int n_,Val def_=Val()):s(Random::get<unsigned long long>()),n(msb(ceil_pow2(n_*4/3+2))),def(def_),key(1<<n),value(1<<n,def),used(1<<n,false){}
  Val get(const Key&k)const{
    int now=get_hash(k);
    while(used[now]&&key[now]!=k)++now&=((1<<n)-1);
    return used[now]?value[now]:def;
  }
  Val& set(const Key&k){
    int now=get_hash(k);
    while(used[now]&&key[now]!=k)++now&=((1<<n)-1);
    key[now]=k;
    used[now]=1;
    return value[now];
  }
  Val &operator[](const Key&k){return set(k);}
  Iterator begin(){return Iterator(*this);}
  Iterator end(){return Iterator(*this,key.size());}
  friend std::ostream &operator<<(std::ostream&os,const HashMap&mp){
    bool first=true;
    os<<'{';
    for(int i=0;i<(1<<mp.n);i++){
      if(mp.used[i]){
        if(first)first=false;
        else os<<',';
        os<<'['<<mp.key[i]<<','<<mp.value[i]<<']';
      }
    }
    os<<'}';
    return os;
  }
};