#pragma once
#include<cassert>
#include "move_ptr.hpp"
namespace bf{
void bit_flip(int v,int work){
  assert(v<work);
  move_ptr(0,work);
  std::cout<<"[-]+";
  move_ptr(work,v);
  std::cout<<"[[-]";
  move_ptr(v,work);
  std::cout<<"-";
  move_ptr(work,v);
  std::cout<<"]";
  move_ptr(v,work);
  std::cout<<"[-";
  move_ptr(work,v);
  std::cout<<"+";
  move_ptr(v,work);
  std::cout<<"]";
  move_ptr(work,0);
}
}