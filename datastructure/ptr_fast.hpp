#pragma once
#include "memory_pool.hpp"
template<typename T>
struct ptr_fast{
private:
  static MemoryPool<T>mp;
  int id;
public:
  ptr_fast():id(-1){}
  ptr_fast(std::nullptr_t):id(-1){}
  T* operator->()const{return mp[id];}
  T& operator*()const{return *mp[id];}
  operator bool()const{return id!=-1;}
  void swap(ptr_fast&s){std::swap(id,s.id);}
  friend bool operator==(const ptr_fast&lhs,const ptr_fast&rhs){return lhs.id==rhs.id;}
  friend bool operator==(const ptr_fast&lhs,std::nullptr_t){return lhs.id==-1;}
  friend bool operator==(std::nullptr_t,const ptr_fast&rhs){return rhs.id==-1;}
  friend bool operator!=(const ptr_fast&lhs,const ptr_fast&rhs){return lhs.id!=rhs.id;}
  friend bool operator!=(const ptr_fast&lhs,std::nullptr_t){return lhs.id!=-1;}
  friend bool operator!=(std::nullptr_t,const ptr_fast&rhs){return rhs.id!=-1;}
  template<typename...Args>
  static ptr_fast make(Args...args){
    ptr_fast res;
    res.id=mp.allocate(std::forward<Args>(args)...);
    return res;
  }
  static ptr_fast clone(ptr_fast s){
    if(s.id==-1)return {};
    else return make(mp[s.id]);
  }
  inline void release(){
    mp.deallocate(id);
    id=-1;
  }
  static void clear(){
    mp.clear();
  }
};
template<typename T>MemoryPool<T>ptr_fast<T>::mp;