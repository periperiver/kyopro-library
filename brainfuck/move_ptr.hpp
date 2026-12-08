#pragma once
#include<iostream>
namespace bf{
void move_ptr(int start,int goal){
  while(start<goal)std::cout<<">",start++;
  while(goal<start)std::cout<<"<",start--;
}
}