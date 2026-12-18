#define PROBLEM "https://judge.yosupo.jp/problem/frequency_table_of_tree_distance"
#include "convolution/ntt_simd.hpp"
#include "graph/frequency_table_tree_distance.hpp"
#include "fastio.hpp"
int main(){
  int n;
  rd(n);
  Tree t(n);
  for(int i=0;i<n-1;i++){
    int u,v;
    rd(u),rd(v);
    t.add_edge(u,v);
  }
  t.build();
  auto ans=frequency_table_tree_distance(t);
  for(int i=1;i<n;i++)wt(ans[i]),wt(" \n"[i+1==n]);
}