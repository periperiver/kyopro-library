#pragma once
#include "memory_pool.hpp"
template<typename T>
struct shared_ptr_fast{
private:
  using count_t=unsigned;
  struct node{
    T v;
    count_t count;
    template<typename...Args>
    node(Args...args):v(std::forward<Args>(args)...),count(1){}
  };
  static MemoryPool<node>mp;
  int id;
  inline void release(){
    if(id!=-1){
      if(!--mp[id]->count){
        mp.deallocate(id);
      }
      id=-1;
    }
  }
public:
  shared_ptr_fast():id(-1){}
  shared_ptr_fast(std::nullptr_t):id(-1){}
  shared_ptr_fast(const shared_ptr_fast&s):id(s.id){
    if(id!=-1)mp[id]->count++;
  }
  shared_ptr_fast(shared_ptr_fast&&s):id(s.id){
    s.id=-1;
  }
  shared_ptr_fast &operator=(const shared_ptr_fast&s){
    if(id==s.id)return *this;
    release();
    id=s.id;
    if(id!=-1)mp[id]->count++;
    return *this;
  }
  shared_ptr_fast &operator=(shared_ptr_fast&&s){
    if(this==&s)return *this;
    release();
    id=s.id;
    s.id=-1;
    return *this;
  }
  T* operator->()const{return &mp[id]->v;}
  T& operator*()const{return mp[id]->v;}
  operator bool()const{return id!=-1;}
  void swap(shared_ptr_fast&s){std::swap(id,s.id);}
  count_t use_count()const{return id==-1?0:mp[id]->count;}
  friend bool operator==(const shared_ptr_fast&lhs,const shared_ptr_fast&rhs){return lhs.id==rhs.id;}
  friend bool operator==(const shared_ptr_fast&lhs,std::nullptr_t){return lhs.id==-1;}
  friend bool operator==(std::nullptr_t,const shared_ptr_fast&rhs){return rhs.id==-1;}
  friend bool operator!=(const shared_ptr_fast&lhs,const shared_ptr_fast&rhs){return lhs.id!=rhs.id;}
  friend bool operator!=(const shared_ptr_fast&lhs,std::nullptr_t){return lhs.id!=-1;}
  friend bool operator!=(std::nullptr_t,const shared_ptr_fast&rhs){return rhs.id!=-1;}
  template<typename...Args>
  static shared_ptr_fast make(Args...args){
    shared_ptr_fast res;
    res.id=mp.allocate(std::forward<Args>(args)...);
    return res;
  }
  static shared_ptr_fast clone(shared_ptr_fast s){
    if(s.id==-1)return {};
    else return make(mp[s.id]->v);
  }
  static void clear(){
    mp.clear();
  }
  ~shared_ptr_fast(){
    release();
  }
};
template<typename T>MemoryPool<typename shared_ptr_fast<T>::node>shared_ptr_fast<T>::mp;