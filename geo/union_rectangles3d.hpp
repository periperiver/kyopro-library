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
  std::vector<std::pair<T,unsigned long long>>buf;
  int p;
  unsigned long long total;
  static int gen(int l,int r){
    static unsigned int x=0715;
    x^=x<<13;
    x^=x>>17;
    x^=x<<5;
    return l+(x%(r-l));
  }
  WeightedMedian(int n):buf(n),p(0),total(0){}
  void add(T x,unsigned long long w){buf[p++]=std::make_pair(x,w),total+=w;}
  T solve(){
    if(p==0)return -1;
    int l=0,r=p;
    unsigned long long before=0;
    while(l<r){
      T pivot=buf[gen(l,r)].first;
      int i=l,j=l,k=r;
      unsigned long long wl=0,we=0;
      while(j<k){
        if(buf[j].first<pivot){
          wl+=buf[j].second;
          std::swap(buf[i++],buf[j++]);
        }
        else if(buf[j].first>pivot){
          std::swap(buf[j],buf[--k]);
        }
        else{
          we+=buf[j++].second;
        }
      }
      if(2*(before+wl)>=total)r=i;
      else if(2*(before+wl+we)<total){
        before+=wl+we;
        l=k;
      }
      else{
        l=i;
        break;
      }
    }
    p=0;
    total=0;
    return buf[l].first;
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
};
template<typename T,typename T3,int n>
struct UnionRectangles3d_small{
  T lx[1<<n],rx[1<<n],ly[1<<n],ry[1<<n],lz[1<<n],rz[1<<n];
  int parity[1<<n];
  UnionRectangles3d_small(){
    parity[0]=1;
    for(int i=1;i<(1<<n);i++){
      int j=i&-i;
      parity[i]=-parity[i-j];
    }
  }
  template<int s>
  __attribute__((target("avx2")))
  void rec(const PartialVector<Rect3d<T>>&a,T*lx_,T*rx_,T*ly_,T*ry_,T*lz_,T*rz_){
    if constexpr(s>=1){
      static constexpr int h=1<<(s-1);
      rec<s-1>(a,lx_,rx_,ly_,ry_,lz_,rz_);
      rec<s-1>(a,lx_+h,rx_+h,ly_+h,ry_+h,lz_+h,rz_+h);
      const Rect3d<T>&rect=a[s-1];
      for(int i=h;i<h*2;i++){
        lx_[i]=std::max(lx_[i],rect.lx);
        rx_[i]=std::min(rx_[i],rect.rx);
        ly_[i]=std::max(ly_[i],rect.ly);
        ry_[i]=std::min(ry_[i],rect.ry);
        lz_[i]=std::max(lz_[i],rect.lz);
        rz_[i]=std::min(rz_[i],rect.rz);
      }
    }
  }
  template<int s=n>
  __attribute__((target("avx2")))
  T3 solve(const PartialVector<Rect3d<T>>&a,T xlen,T ylen,T zlen){
    if constexpr(s>=0){
      if(s>a.size())return solve<s-1>(a,xlen,ylen,zlen);
      else{
        for(int i=0;i<(1<<s);i++){
          lx[i]=0;
          rx[i]=xlen;
          ly[i]=0;
          ry[i]=ylen;
          lz[i]=0;
          rz[i]=zlen;
        }
        rec<s>(a,lx,rx,ly,ry,lz,rz);
        for(int i=0;i<(1<<s);i++){
          rx[i]=std::max(rx[i],lx[i]);
          ry[i]=std::max(ry[i],ly[i]);
          rz[i]=std::max(rz[i],lz[i]);
        }
        if constexpr(s<=2){
          T3 ans=0;
          for(int i=0;i<(1<<s);i++){
            ans+=T3(rx[i]-lx[i])*T3(ry[i]-ly[i])*T3(rz[i]-lz[i])*parity[i];
          }
          return ans;
        }
        else{
          T3 ans0=0,ans1=0,ans2=0,ans3=0;
          for(int i=0;i<(1<<s);i+=4){
            ans0+=T3(rx[i]-lx[i])*T3(ry[i]-ly[i])*T3(rz[i]-lz[i])*parity[i];
            ans1+=T3(rx[i+1]-lx[i+1])*T3(ry[i+1]-ly[i+1])*T3(rz[i+1]-lz[i+1])*parity[i+1];
            ans2+=T3(rx[i+2]-lx[i+2])*T3(ry[i+2]-ly[i+2])*T3(rz[i+2]-lz[i+2])*parity[i+2];
            ans3+=T3(rx[i+3]-lx[i+3])*T3(ry[i+3]-ly[i+3])*T3(rz[i+3]-lz[i+3])*parity[i+3];
          }
          return ans0+ans1+ans2+ans3;
        }
      }
    }
    __builtin_unreachable();
  }
};
template<typename T,typename T3>
struct UnionRectangles3d{
  IntervalCompressor<T>compressor;
  WeightedMedian<T>wm;
  std::vector<std::pair<T,T>>buf;
  ManyVectors<Rect3d<T>>rectangles;
  T3 ans;
  static constexpr int threshold=8;
  UnionRectangles3d_small<T,T3,threshold>small;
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
    if(a.size()<=threshold){
      ans+=small.solve(a,xlen,ylen,zlen);
      rectangles.back(a.cap);
      return;
    }
    for(const Rect3d<T>&rect:a){
      unsigned long long w=0;
      if(rect.ly>0)w+=307592244;
      if(rect.ry<ylen)w+=307592244;
      if(rect.lz>0)w+=387541943;
      if(rect.rz<zlen)w+=387541943;
      if(w>0){
        if(rect.lx>0)wm.add(rect.lx,w);
        if(rect.rx<xlen)wm.add(rect.rx,w);
      }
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