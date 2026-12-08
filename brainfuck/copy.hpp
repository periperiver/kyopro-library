#pragma once
#include<iostream>
#include<cassert>
#include "move_ptr.hpp"
namespace bf{
void copy(int v1,int v2,int work){
  assert(v1!=v2);
  assert(v1!=work);
  assert(v2!=work);
  move_ptr(0,v2);
  std::cout<<"[-]";
  move_ptr(v2,work);
  std::cout<<"[-]";
  move_ptr(work,v1);
  std::cout<<"[-";
  move_ptr(v1,work);
  std::cout<<"+";
  move_ptr(work,v1);
  std::cout<<"]";
  move_ptr(v1,work);
  std::cout<<"[-";
  move_ptr(work,v1);
  std::cout<<"+";
  move_ptr(v1,v2);
  std::cout<<"+";
  move_ptr(v2,work);
  std::cout<<"]";
  move_ptr(work,0);
}
}