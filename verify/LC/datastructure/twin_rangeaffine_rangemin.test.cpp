#define PROBLEM "https://judge.yosupo.jp/problem/range_linear_add_range_min"
#include "datastructure/twin_rangeaffine_rangemin.hpp"
#include "fastio.hpp"
int main(){
  int n,q;
  rd(n),rd(q);
  std::vector<Point<long long>>a(n);
  for(int i=0;i<n;i++){
    a[i].x=i;
    rd(a[i].y);
  }
  TwinRangeAffineRangeMin<long long,__int128_t>seg(a);
  while(q--){
    int t,l,r;
    rd(t),rd(l),rd(r);
    if(t==0){
      int b,c;
      rd(b),rd(c);
      seg.apply(l,r,1,0,0,b,1,c);
    }
    else{
      wt(seg.min(l,r).first.y),wt('\n');
    }
  }
}