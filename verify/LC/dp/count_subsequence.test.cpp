#define PROBLEM "https://judge.yosupo.jp/problem/number_of_subsequences"
#include "dp/count_subsequence.hpp"
#include "math/modint.hpp"
#include "fastio.hpp"
using mint=mint998;
int main(){
  int n;
  rd(n);
  std::vector<int>a(n);
  for(int&x:a)rd(x);
  wt(count_subsequence<mint>(a).val()),wt('\n');
}