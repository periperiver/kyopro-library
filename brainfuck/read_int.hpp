// #pragma once
// #include "copy.hpp"
// #include "bit_flip.hpp"
// #include "if.hpp"
// namespace bf{
// void read_int(int v,int width,int work){
//   assert(width>0);
//   assert(v+width<=work);
//   move_ptr(0,v);
//   work-=v;
//   for(int i=0;i<width;i++){
//     std::cout<<",";
//     copy(i,work,work+1);
//     move_ptr(i,work+1);
//     std::cout<<"[-]++++++++++<";
//     if_eq(0,1,[&](){
//       if(i+1<width){
//         move_ptr(work,0);
//         for(int j=i;j>=0;j--){
//           copy(j,width-i-1+j,work+2);
//         }
//         move_ptr(0,work);
//       }
//     },[](){});
//     move_ptr(work,0);
//     copy(i,work,work+1);
//   }
//   move_ptr(v,0);
// }
// }