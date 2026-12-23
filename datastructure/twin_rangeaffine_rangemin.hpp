#pragma once
#include<vector>
#include<cassert>
#include<limits>
#include "../math/cyclic_ternary_search.hpp"
#include "../geo/point.hpp"
template<typename T,typename T2>
struct TwinRangeAffineRangeMin{
private:
  static constexpr T inf=std::numeric_limits<T>::max();
  struct Affine{
    T a,b,c,d,e,f;
    Affine():a(1),b(0),c(0),d(0),e(1),f(0){}
    Affine(T a,T b,T c,T d,T e,T f):a(a),b(b),c(c),d(d),e(e),f(f){}
    Affine operator()(Affine rhs)const{
      Affine res;
      res.a=a*rhs.a+b*rhs.d;
      res.b=a*rhs.b+b*rhs.e;
      res.c=a*rhs.c+b*rhs.f+c;
      res.d=d*rhs.a+e*rhs.d;
      res.e=d*rhs.b+e*rhs.e;
      res.f=d*rhs.c+e*rhs.f+f;
      return res;
    }
    Point<T> operator()(Point<T>p)const{
      Point<T>res;
      res.x=p.x*a+p.y*b+c;
      res.y=p.x*d+p.y*e+f;
      return res;
    }
    auto operator<=>(const Affine&rhs)const=default;
    inline bool has_lazy()const{return *this!=Affine();}
  };
  int n,m;
  std::vector<int>idx;
  std::vector<Point<T>>dat;
  std::vector<Affine>lazy;
  std::vector<bool>modified;
  std::vector<int>ch_size;
  std::vector<int>buf,ch_buf;
  static constexpr int bucket_size(int n){
    return std::max<int>(1,std::sqrt(n)/2);
  }
  static constexpr bool is_convex(Point<T>a,Point<T>b,Point<T>c){
    b-=a,c-=a;
    return T2(b.x)*T2(c.y)>T2(b.y)*T2(c.x);
  }
  void build(int p){
    if(m<=2){
      std::iota(idx.begin()+p*m,idx.begin()+(p+1)*m,p*m);
      ch_size[p]=m;
      return;
    }
    std::iota(buf.begin(),buf.end(),p*m);
    std::sort(buf.begin(),buf.end(),[&](int lhs,int rhs){return dat[lhs]<dat[rhs];});
    int&sz=ch_size[p]=0;
    for(int i:buf){
      while(sz>=2){
        int p1=ch_buf[sz-2],p2=ch_buf[sz-1];
        if(is_convex(dat[p1],dat[p2],dat[i]))break;
        sz--;
      }
      ch_buf[sz++]=i;
    }
    int border=sz-1;
    for(int j=m-2;j>=0;j--){
      int i=buf[j];
      while(sz>=border+2){
        int p1=ch_buf[sz-2],p2=ch_buf[sz-1];
        if(is_convex(dat[p1],dat[p2],dat[i]))break;
        sz--;
      }
      ch_buf[sz++]=i;
    }
    sz--;
    std::copy(ch_buf.begin(),ch_buf.begin()+sz,idx.begin()+p*m);
  }
  void push(int p){
    if(lazy[p].has_lazy()){
      int l=p*m,r=std::min((p+1)*m,n);
      for(int i=l;i<r;i++)dat[i]=lazy[p](dat[i]);
      lazy[p]=Affine();
    }
  }
  std::pair<Point<T>,int>query(int p){
    if(modified[p]){
      build(p);
      modified[p]=false;
    }
    T d=lazy[p].d,e=lazy[p].e;
    int opt=cyclic_ternary_search(ch_size[p],[&](int i){
      const Point<T>&pt=dat[idx[p*m+i]];
      return d*pt.x+e*pt.y;
    }).first;
    int id=idx[p*m+opt];
    return std::make_pair(lazy[p](dat[id]),id);
  }
public:
  TwinRangeAffineRangeMin(){}
  explicit TwinRangeAffineRangeMin(int n):n(n),m(bucket_size(n)),idx((n+m-1)/m*m),dat((n+m-1)/m*m),lazy((n+m-1)/m),modified((n+m-1)/m,true),ch_size((n+m-1)/m),buf(m),ch_buf(m*2){
  }
  explicit TwinRangeAffineRangeMin(std::vector<Point<T>>init):n(init.size()),m(bucket_size(n)),idx((n+m-1)/m*m),dat((n+m-1)/m*m),lazy((n+m-1)/m),modified((n+m-1)/m,true),ch_size((n+m-1)/m),buf(m),ch_buf(m*2){
    std::copy(init.begin(),init.end(),dat.begin());
  }
  void apply(int l,int r,T a,T b,T c,T d,T e,T f){
    assert(0<=l&&l<=r&&r<=n);
    if(l==r)return;
    Affine op(a,b,c,d,e,f);
    if(l/m==r/m){
      int p=l/m;
      push(p);
      for(int i=l;i<r;i++)dat[i]=op(dat[i]);
      modified[p]=true;
      return;
    }
    if(l%m!=0){
      push(l/m);
      int nl=(l/m+1)*m;
      for(int i=l;i<nl;i++)dat[i]=op(dat[i]);
      modified[l/m]=true;
      l=nl;
    }
    if(r%m!=0){
      push(r/m);
      int nr=r/m*m;
      for(int i=nr;i<r;i++)dat[i]=op(dat[i]);
      modified[r/m]=true;
      r=nr;
    }
    l/=m,r/=m;
    for(int i=l;i<r;i++)lazy[i]=op(lazy[i]);
  }
  std::pair<Point<T>,int>min(int l,int r){
    assert(0<=l&&l<r&&r<=n);
    Point<T>res(inf,inf);
    int idx=-1;
    if(l/m==r/m){
      push(l/m);
      for(int i=l;i<r;i++){
        if(res.y>dat[i].y)res=dat[i],idx=i;
      }
      return std::make_pair(res,idx);
    }
    if(l%m!=0){
      push(l/m);
      int nl=(l/m+1)*m;
      for(int i=l;i<nl;i++){
        if(res.y>dat[i].y)res=dat[i],idx=i;
      }
      l=nl;
    }
    if(r%m!=0){
      push(r/m);
      int nr=r/m*m;
      for(int i=nr;i<r;i++){
        if(res.y>dat[i].y)res=dat[i],idx=i;
      }
      r=nr;
    }
    l/=m,r/=m;
    for(int i=l;i<r;i++){
      auto [b,bi]=query(i);
      if(res.y>b.y)res=b,idx=bi;
    }
    return std::make_pair(res,idx);
  }
};