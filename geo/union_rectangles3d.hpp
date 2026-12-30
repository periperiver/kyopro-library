#pragma once
#include<vector>
#include<algorithm>
#include<cassert>
#include<limits>
#include<cmath>
#include "../datastructure/many_vectors.hpp"
namespace union_rectangles3d_impl{
template<typename T>
struct IntervalCompressor{
  std::vector<std::pair<T,T>>buf;
  std::vector<T>sum;
  void build(const std::vector<std::pair<T,T>>&s){
    buf.clear();
    for(int i=0;i<s.size();i++){
      auto [l,r]=s[i];
      while(!buf.empty()&&buf.back().second>=l){
        if(l>buf.back().first)l=buf.back().first;
        buf.pop_back();
      }
      buf.emplace_back(l,r);
    }
    sum.resize(buf.size()+1);
    sum[0]=0;
    for(int i=0;i<(int)buf.size();i++)sum[i+1]=sum[i]+buf[i].second-buf[i].first;
  }
  T query(T p)const{
    int key=std::lower_bound(buf.begin(),buf.end(),std::make_pair(p,0))-buf.begin();
    T res=sum[key];
    if(key--){
      if(buf[key].second>p)res-=buf[key].second-p;
    }
    return p-res;
  }
};
template<typename T>
struct WeightedMedian{
  std::vector<std::pair<T,unsigned>>buf;
  int p=0;
  WeightedMedian(int n):buf(n),p(0){}
  void add(T x,unsigned w){buf[p++]=std::make_pair(x,w);}
  T solve(){
    std::sort(buf.begin(),buf.begin()+p);
    unsigned lw=0,rw=0;
    for(int i=0;i<p;i++)rw+=buf[i].second;
    T res=-1;
    for(int i=0;i<p;i++){
      lw+=buf[i].second;
      rw-=buf[i].second;
      if(lw>=rw){
        res=buf[i].first;
        break;
      }
    }
    p=0;
    return res;
  }
};
template<typename T>
struct Rect3d{
  T lx,rx,ly,ry,lz,rz;
  Rect3d(){}
  Rect3d(T lx,T rx,T ly,T ry,T lz,T rz):lx(lx),rx(rx),ly(ly),ry(ry),lz(lz),rz(rz){}
  template<typename T3>
  T3 area()const{return T3(rx-lx)*T3(ry-ly)*T3(rz-lz);}
  void rotate(){
    std::swap(lx,ly),std::swap(ly,lz);
    std::swap(rx,ry),std::swap(ry,rz);
  }
  friend std::ostream&operator<<(std::ostream&os,const Rect3d&s){
    os<<"["<<s.lx<<' '<<s.rx<<' '<<s.ly<<' '<<s.ry<<' '<<s.lz<<' '<<s.rz<<"]";
    return os;
  }
};
template<typename T,typename T3>
struct UnionRectangles3d{
  IntervalCompressor<T>compressor;
  WeightedMedian<T>wm;
  std::vector<std::pair<T,T>>buf;
  ManyVectors<Rect3d<T>>rectangles;
  T3 ans;
  void compress(PartialVector<Rect3d<T>>&a,T&xlen,T&ylen,T&zlen){
    buf.clear();
    for(const auto&[lx,rx,ly,ry,lz,rz]:a){
      if(ly==0&&ry==ylen&&lz==0&&rz==zlen)buf.emplace_back(lx,rx);
    }
    std::sort(buf.begin(),buf.end(),[](std::pair<T,T>lhs,std::pair<T,T>rhs){return lhs.second<rhs.second;});
    compressor.build(buf);
    for(auto&[lx,rx,ly,ry,lz,rz]:a){
      lx=compressor.query(lx);
      rx=compressor.query(rx);
    }
    xlen=compressor.query(xlen);
    a.resize(std::remove_if(a.begin(),a.end(),[](const Rect3d<T>&rect){return rect.lx==rect.rx;})-a.begin());
  }
  UnionRectangles3d(std::vector<Rect3d<T>>a,T xlen,T ylen,T zlen):wm(a.size()*2),ans(0){
    PartialVector<Rect3d<T>>rect=rectangles.allocate(a);
    rec(rect,xlen,ylen,zlen);
  }
  void rec(PartialVector<Rect3d<T>>a,T xlen,T ylen,T zlen){
    for(int i=0;i<3;i++){
      compress(a,xlen,ylen,zlen);
      for(Rect3d<T>&rect:a)rect.rotate();
      std::swap(xlen,ylen),std::swap(ylen,zlen);
    }
    if(xlen==0||ylen==0||zlen==0){
      rectangles.back(a.cap);
      return;
    }
    if(a.size()<=1){
      ans+=T3(xlen)*T3(ylen)*T3(zlen);
      if(!a.empty())ans-=a[0].template area<T3>();
      rectangles.back(a.cap);
      return;
    }
    for(const Rect3d<T>&rect:a){
      unsigned w=0;
      if(rect.ly>0)w+=504;
      if(rect.ry<ylen)w+=504;
      if(rect.lz>0)w+=635;
      if(rect.rz<zlen)w+=635;
      if(rect.lx>0)wm.add(rect.lx,w);
      if(rect.rx<xlen)wm.add(rect.rx,w);
    }
    T split_x=wm.solve();
    if(split_x==-1)split_x=xlen/2;
    PartialVector<Rect3d<T>>a_l=rectangles.allocate(a.size()),a_r=rectangles.allocate(a.size());
    a_l.clear(),a_r.clear();
    for(const auto&[lx,rx,ly,ry,lz,rz]:a){
      if(split_x<=lx)a_r.push_back(Rect3d<T>(ly,ry,lz,rz,lx-split_x,rx-split_x));
      else if(rx<=split_x)a_l.push_back(Rect3d<T>(ly,ry,lz,rz,lx,rx));
      else{
        a_l.push_back(Rect3d<T>(ly,ry,lz,rz,lx,split_x));
        a_r.push_back(Rect3d<T>(ly,ry,lz,rz,0,rx-split_x));
      }
    }
    rec(a_r,ylen,zlen,xlen-split_x);
    rec(a_l,ylen,zlen,split_x);
    rectangles.back(a.cap);
  }
};
template<typename T,typename T3>
T3 union_rectangles3d(const std::vector<std::tuple<T,T,T,T,T,T>>&a){
  static constexpr T minf=std::numeric_limits<T>::min();
  static constexpr T inf=std::numeric_limits<T>::max();
  if(a.empty())return 0;
  T lowx=inf,highx=minf;
  T lowy=inf,highy=minf;
  T lowz=inf,highz=minf;
  for(const auto&[lx,rx,ly,ry,lz,rz]:a){
    assert(lx<rx);
    assert(ly<ry);
    assert(lz<rz);
    if(lowx>lx)lowx=lx;
    if(highx<rx)highx=rx;
    if(lowy>ly)lowy=ly;
    if(highy<ry)highy=ry;
    if(lowz>lz)lowz=lz;
    if(highz<rz)highz=rz;
  }
  std::vector<Rect3d<T>>rects(a.size());
  for(int i=0;i<(int)a.size();i++){
    const auto&[lx,rx,ly,ry,lz,rz]=a[i];
    rects[i]=Rect3d<T>(lx-lowx,rx-lowx,ly-lowy,ry-lowy,lz-lowz,rz-lowz);
  }
  T3 ans=T3(highx-lowx)*T3(highy-lowy)*T3(highz-lowz);
  ans-=UnionRectangles3d<T,T3>(std::move(rects),highx-lowx,highy-lowy,highz-lowz).ans;
  return ans;
}
}
using union_rectangles3d_impl::union_rectangles3d;