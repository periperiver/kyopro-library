#pragma once
#include<vector>
#include<array>
#include<memory>
#include<utility>
#include<new>
template<typename T>
struct MemoryPool{
  union node{
    int next;
    alignas(T) char storage[sizeof(T)];
  };
  static constexpr int lg=12;
  static constexpr int N=1<<lg;
  std::vector<std::unique_ptr<node[]>>pool;
  int head;
  int i;
  void expand(){
    pool.emplace_back(std::make_unique<node[]>(N));
  }
  MemoryPool():head(-1),i(0){}
  template<typename...Args>
  int allocate(Args&&...args){
    int res;
    if(head!=-1){
      res=head;
      head=pool[head>>lg][head&(N-1)].next;
    }
    else{
      res=i++;
      if((res>>lg)==(int)pool.size())expand();
    }
    new (pool[res>>lg][res&(N-1)].storage) T(std::forward<Args>(args)...);
    return res;
  }
  inline void deallocate(int k){
    if(k<i){
      (*this)[k]->~T();
      pool[k>>lg][k&(N-1)].next=head;
      head=k;
    }
  }
  void clear(){
    head=-1;
    i=0;
  }
  T* operator[](int k)const{return reinterpret_cast<T*>(pool[k>>lg][k&(N-1)].storage);}
  int size()const{return i;}
};