#pragma once
#include<vector>
#include<array>
#include<memory>
#include<utility>
#include<new>
template<typename T>
struct MemoryPool{
  union node{
    node *next;
    alignas(T) char storage[sizeof(T)];
  };
  static constexpr int lg=12;
  static constexpr int N=1<<lg;
  std::vector<std::unique_ptr<node[]>>pool;
  node *head;
  int i,j;
  void expand(){
    pool.emplace_back(std::make_unique<node[]>(N));
  }
  MemoryPool():head(nullptr),i(0),j(0){expand();}
  template<typename...Args>
  T* allocate(Args&&...args){
    node* ptr;
    if(head){
      ptr=head;
      head=head->next;
    }
    else{
      ptr=&pool[i][j++];
      if(j==N){
        i++,j=0;
        if(i==(int)pool.size())expand();
      }
    }
    return new (ptr->storage) T(std::forward<Args>(args)...);
  }
  void deallocate(T*ptr){
    node *p=reinterpret_cast<node*>(ptr);
    p->next=head;
    head=p;
  }
  void clear(){
    head=nullptr;
    i=j=0;
  }
  T* operator[](int k)const{return reinterpret_cast<T*>(pool[k>>lg][k&(N-1)].storage);}
  int size()const{return (i<<lg)+j;}
};