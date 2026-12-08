// #pragma once
// #include "copy.hpp"
// #include "bit_flip.hpp"
// namespace bf{
// void read_int(int v,int width,int work){
//   assert(width>0);
//   assert(v+width<=work);
//   move_ptr(0,v);
//   work-=v;
//   for(int i=0;i<width;i++){
//     std::cout<<",";
//     copy(i,work,work+1);
//     move_ptr(i,work);
//     std::cout<<"----------";
//     bit_flip(0,1);
//     std::cout<<"[";
//   }
//   move_ptr(v,0);
// }
// }