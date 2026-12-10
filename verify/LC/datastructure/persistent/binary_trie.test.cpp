#define PROBLEM "https://judge.yosupo.jp/problem/set_xor_min"
#include "datastructure/persistent/binary_trie.hpp"
#include "fastio.hpp"
int main(){
  PersistentBinaryTrie<int>bt;
  int q;
  rd(q);
  while(q--){
    int t,x;
    rd(t),rd(x);
    if(t==0){
      if(bt.count(x)==0)bt=bt.insert(x);
    }
    else if(t==1){
      if(bt.count(x)==1)bt=bt.erase(x);
    }
    else{
      wt(bt.xor_min(x)),wt('\n');
    }
  }
}