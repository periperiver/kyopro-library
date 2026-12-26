#pragma once
#include<vector>
#include<queue>
#include<array>
#include<cassert>
#include "../datastructure/csr_array.hpp"
template<int K>
struct Automaton{
  std::vector<std::array<int,K>>g;
  std::vector<bool>ac;
  Automaton(){}
  explicit Automaton(int n):g(n,[](){std::array<int,K>res;res.fill(-1);return res;}()),ac(n){}
  int size()const{return g.size();}
  std::array<int,K>&operator[](int x){return g[x];}
  const std::array<int,K>&operator[](int x)const{return g[x];}
  void set_fail(){
    bool f=false;
    for(const std::array<int,K>&a:g){
      for(int x:a)f|=x==-1;
    }
    if(f){
      int n=g.size();
      g.emplace_back([&n](){std::array<int,K>res;res.fill(n);return res;}());
      ac.push_back(false);
      for(std::array<int,K>&a:g){
        for(int&x:a)if(x==-1)x=n;
      }
    }
  }
  void minimize(){
    set_fail();
    int n=g.size();
    std::queue<int>que;
    std::vector<bool>reach(n,false);
    reach[0]=true;
    que.push(0);
    while(!que.empty()){
      int x=que.front();que.pop();
      for(int i=0;i<(int)K;i++){
        if(!reach[g[x][i]]){
          reach[g[x][i]]=true;
          que.push(g[x][i]);
        }
      }
    }
    csr_array<int>rev=[&](){
      std::vector<std::pair<int,int>>res;
      for(int i=0;i<n;i++)if(reach[i]){
        for(int j=0;j<(int)K;j++){
          res.emplace_back(g[i][j]*K+j,i);
        }
      }
      return csr_array<int>(n*K,res);
    }();
    std::vector<std::vector<int>>block(2);
    for(int i=0;i<n;i++)if(reach[i])block[ac[i]].push_back(i);
    std::erase_if(block,[](const std::vector<int>&x){return x.empty();});
    std::vector<int>belong(n),pos(n);
    for(int i=0;i<(int)block.size();i++){
      for(int j=0;j<(int)block[i].size();j++){
        belong[block[i][j]]=i;
        pos[block[i][j]]=j;
      }
    }
    std::queue<std::pair<int,int>>que2;
    std::vector<std::array<bool,K>>inq(n,std::array<bool,K>{});
    auto add=[&](int i,int j)->void {
      if(!inq[i][j]){
        inq[i][j]=true;
        que2.emplace(i,j);
      }
    };
    if((int)block.size()==2){
      int id=block[0].size()<block[1].size();
      for(int i=0;i<(int)K;i++)add(id,i);
    }
    std::vector<int>vis(block.size());
    std::vector<int>head(block.size(),-1);
    std::vector<int>nxt(n,-1);
    int t=0;
    std::vector<int>pre,touched;
    while(!que2.empty()){
      auto [a,c]=que2.front();que2.pop();
      pre.clear();
      for(int u:block[a]){
        for(int v:rev[u*K+c])pre.push_back(v);
      }
      t++;
      touched.clear();
      for(int u:pre){
        int b=belong[u];
        if(vis[b]!=t){
          vis[b]=t;
          touched.push_back(b);
          head[b]=-1;
        }
        nxt[u]=head[b];
        head[b]=u;
      }
      for(int b:touched){
        int r=block[b].size();
        for(int u=head[b];u!=-1;u=nxt[u]){
          int i=pos[u];
          int j=--r;
          int v=block[b][j];
          std::swap(block[b][i],block[b][j]);
          pos[u]=j;
          pos[v]=i;
        }
        if(r==0||r==(int)block[b].size())continue;
        block.emplace_back(block[b].begin()+r,block[b].end());
        block[b].resize(r);
        inq.emplace_back(std::array<bool,K>{});
        vis.emplace_back(0);
        head.emplace_back(-1);
        for(int i=0;i<(int)block.back().size();i++){
          int u=block.back()[i];
          belong[u]=block.size()-1;
          pos[u]=i;
        }
        for(int i=0;i<(int)K;i++){
          if(inq[b][i]){
            add(block.size()-1,i);
          }
          else{
            if(block[b].size()<block.back().size())add(b,i);
            else add(block.size()-1,i);
          }
        }
      }
    }
    int m=block.size();
    std::vector<std::array<int,K>>res(m,std::array<int,K>{});
    std::vector<int>idx(n,-1);
    for(int i=0;i<m;i++)for(int j:block[i])idx[j]=i;
    for(int i=0;i<n;i++)if(reach[i]){
      int ni=idx[i];
      for(int j=0;j<(int)K;j++){
        int to=idx[g[i][j]];
        res[ni][j]=to;
      }
    }
    std::vector<bool>acc(m);
    for(int i=0;i<n;i++)if(reach[i]&&ac[i])acc[idx[i]]=true;
    int d=idx[0];
    std::swap(res[d],res[0]);
    int temp=acc[0];
    acc[0]=acc[d];
    acc[d]=temp;
    for(std::array<int,K>&to:res)for(int&x:to){
      if(x==0||x==d)x^=d;
    }
    g=std::move(res);
    ac=std::move(acc);
  }
  friend Automaton operator&(Automaton a,Automaton b){
    a.set_fail();
    b.set_fail();
    Automaton res(a.size()*b.size());
    for(int i=0;i<a.size();i++)for(int j=0;j<b.size();j++){
      for(int k=0;k<K;k++){
        res[i*b.size()+j][k]=a[i][k]*b.size()+b[j][k];
      }
      res.ac[i*b.size()+j]=a.ac[i]&&b.ac[j];
    }
    return res;
  }
  friend Automaton operator|(Automaton a,Automaton b){
    a.set_fail();
    b.set_fail();
    Automaton res(a.size()*b.size());
    for(int i=0;i<a.size();i++)for(int j=0;j<b.size();j++){
      for(int k=0;k<K;k++){
        res[i*b.size()+j][k]=a[i][k]*b.size()+b[j][k];
      }
      res.ac[i*b.size()+j]=a.ac[i]||b.ac[j];
    }
    return res;
  }
  std::vector<int>topological_order(){
    std::vector<int>res;
    int p=0;
    std::vector<int>deg(size());
    for(int i=0;i<size();i++)for(int j=0;j<K;j++)if(g[i][j]!=-1)deg[g[i][j]]++;
    for(int i=0;i<size();i++)if(deg[i]==0)res.push_back(i);
    while(p<(int)res.size()){
      int x=res[p++];
      for(int i=0;i<K;i++)if(g[x][i]!=-1){
        if(!--deg[g[x][i]])res.push_back(g[x][i]);
      }
    }
    return res;
  }
};
template<int K=10>
Automaton<K>digit_dp(std::string s){
  assert(!s.empty());
  assert(s[0]!='0');
  assert(std::all_of(s.begin(),s.end(),[&](char c){return '0'<=c&&c<'0'+K;}));
  int n=s.size();
  Automaton<K>res(n*2+1);
  for(int i=0;i<n;i++){
    int c=s[i]-'0';
    for(int j=(i==0);j<c;j++){
      res[i][j]=n+1+i;
    }
    res[i][c]=i+1;
    if(i+1<n){
      for(int j=c+1;j<K;j++){
        res[i][j]=n+2+i;
      }
    }
  }
  for(int i=n+1;i<n*2;i++)for(int j=0;j<K;j++)res[i][j]=i+1;
  for(int i=1;i<n*2+1;i++)res.ac[i]=true;
  res.set_fail();
  return res;
}