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
  struct node{
    Key key;
    Val value;
    bool used;
    node(Val v):key(),value(v),used(0){}
  };
  std::vector<node>dat;
  inline  int get_hash(const Key&key)const{
    return ((std::hash<Key>{}(key)+s)*11400714819323198485ull)>>(64-n);
  }
public:
  struct Iterator{
    using itr=typename std::vector<node>::iterator;
    itr p,p2;
    Iterator operator++(){
      ++p2;
      step();
      return *this;
    }
    inline void step(){
      while(p!=p2&&!p->used)++p;
    }
    std::pair<const Key&,Val&> operator*(){
      return {p->key,p->value};
    }
    bool operator!=(Iterator rhs){return p!=rhs.p;}
  };
  HashMap(){}
  HashMap(int n_,Val def_=Val()):s(Random::get<unsigned long long>()),n(std::max(1,msb(ceil_pow2(n_*4/3)))),def(def_),dat(1<<n,def){}
  Val get(const Key&k)const{
    int now=get_hash(k);
    while(dat[now].used&&dat[now].key!=k)++now&=((1<<n)-1);
    return dat[now].used?dat[now].value:def;
  }
  Val& set(const Key&k){
    int now=get_hash(k);
    while(dat[now].used&&dat[now].key!=k)++now&=((1<<n)-1);
    dat[now].key=k;
    dat[now].used=true;
    return dat[now].value;
  }
  Val &operator[](const Key&k){return set(k);}
  Iterator begin(){
    Iterator res;
    res.p=dat.begin();
    res.p2=dat.end();
    res.step();
    return res;
  }
  Iterator end(){
    Iterator res;
    res.p=res.p2=dat.end();
    return res;
  }
  friend std::ostream &operator<<(std::ostream&os,const HashMap&mp){
    bool first=true;
    os<<'{';
    for(const auto&v:mp.dat){
      if(v.used){
        if(first)first=false;
        else os<<",";
        os<<'['<<v.key<<','<<v.value<<']';
      }
    }
    os<<'}';
    return os;
  }
};