#pragma once
#include<vector>
#include<algorithm>
#include<cassert>
#include<limits>
#include<cmath>
#include<immintrin.h>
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
  friend Rect3d operator&(const Rect3d&lhs,const Rect3d&rhs){
    Rect3d res(std::max(lhs.lx,rhs.lx),std::min(lhs.rx,rhs.rx),std::max(lhs.ly,rhs.ly),std::min(lhs.ry,rhs.ry),std::max(lhs.lz,rhs.lz),std::min(lhs.rz,rhs.rz));
    if(res.rx<res.lx)res.rx=res.lx;
    if(res.ry<res.ly)res.ry=res.ly;
    if(res.rz<res.lz)res.rz=res.lz;
    return res;
  }
};
template<typename T,typename T3,int n>
struct UnionRectangles3d_small{
  alignas(32) T lx[1<<n],rx[1<<n],ly[1<<n],ry[1<<n],lz[1<<n],rz[1<<n];
  int parity[1<<n];
  UnionRectangles3d_small(){
    parity[0]=1;
    for(int i=1;i<(1<<n);i++){
      int j=i&-i;
      parity[i]=-parity[i-j];
    }
  }
  inline void apply(int i,const Rect3d<T>&rect){
    lx[i]=std::max(lx[i],rect.lx);
    rx[i]=std::min(rx[i],rect.rx);
    ly[i]=std::max(ly[i],rect.ly);
    ry[i]=std::min(ry[i],rect.ry);
    lz[i]=std::max(lz[i],rect.lz);
    rz[i]=std::min(rz[i],rect.rz);
  }
  template<int s>
  __attribute__((target("avx2")))
  void init_simd32(const PartialVector<Rect3d<T>>&a,T xlen,T ylen,T zlen){
    {
      __m256i lx_=_mm256_set_epi32(std::max({a[0].lx,a[1].lx,a[2].lx}),std::max(a[1].lx,a[2].lx),std::max(a[0].lx,a[2].lx),a[2].lx,std::max(a[0].lx,a[1].lx),a[1].lx,a[0].lx,0);
      __m256i rx_=_mm256_set_epi32(std::min({a[0].rx,a[1].rx,a[2].rx}),std::min(a[1].rx,a[2].rx),std::min(a[0].rx,a[2].rx),a[2].rx,std::min(a[0].rx,a[1].rx),a[1].rx,a[0].rx,xlen);
      __m256i ly_=_mm256_set_epi32(std::max({a[0].ly,a[1].ly,a[2].ly}),std::max(a[1].ly,a[2].ly),std::max(a[0].ly,a[2].ly),a[2].ly,std::max(a[0].ly,a[1].ly),a[1].ly,a[0].ly,0);
      __m256i ry_=_mm256_set_epi32(std::min({a[0].ry,a[1].ry,a[2].ry}),std::min(a[1].ry,a[2].ry),std::min(a[0].ry,a[2].ry),a[2].ry,std::min(a[0].ry,a[1].ry),a[1].ry,a[0].ry,ylen);
      __m256i lz_=_mm256_set_epi32(std::max({a[0].lz,a[1].lz,a[2].lz}),std::max(a[1].lz,a[2].lz),std::max(a[0].lz,a[2].lz),a[2].lz,std::max(a[0].lz,a[1].lz),a[1].lz,a[0].lz,0);
      __m256i rz_=_mm256_set_epi32(std::min({a[0].rz,a[1].rz,a[2].rz}),std::min(a[1].rz,a[2].rz),std::min(a[0].rz,a[2].rz),a[2].rz,std::min(a[0].rz,a[1].rz),a[1].rz,a[0].rz,zlen);
      for(int i=0;i<(1<<s);i+=8){
        _mm256_store_si256((__m256i*)(lx+i),lx_);
        _mm256_store_si256((__m256i*)(rx+i),rx_);
        _mm256_store_si256((__m256i*)(ly+i),ly_);
        _mm256_store_si256((__m256i*)(ry+i),ry_);
        _mm256_store_si256((__m256i*)(lz+i),lz_);
        _mm256_store_si256((__m256i*)(rz+i),rz_);
      }
    }
    for(int i=3;i<s;i++){
      __m256i lx_=_mm256_set1_epi32(a[i].lx);
      __m256i rx_=_mm256_set1_epi32(a[i].rx);
      __m256i ly_=_mm256_set1_epi32(a[i].ly);
      __m256i ry_=_mm256_set1_epi32(a[i].ry);
      __m256i lz_=_mm256_set1_epi32(a[i].lz);
      __m256i rz_=_mm256_set1_epi32(a[i].rz);
      int w=1<<i;
      for(int j=0;j<(1<<s);j+=w*2){
        for(int k=0;k<w;k+=8){
          __m256i lx2=_mm256_load_si256((__m256i*)(lx+j+w+k));
          _mm256_store_si256((__m256i*)(lx+j+w+k),_mm256_max_epi32(lx_,lx2));
          __m256i rx2=_mm256_load_si256((__m256i*)(rx+j+w+k));
          _mm256_store_si256((__m256i*)(rx+j+w+k),_mm256_min_epi32(rx_,rx2));
          __m256i ly2=_mm256_load_si256((__m256i*)(ly+j+w+k));
          _mm256_store_si256((__m256i*)(ly+j+w+k),_mm256_max_epi32(ly_,ly2));
          __m256i ry2=_mm256_load_si256((__m256i*)(ry+j+w+k));
          _mm256_store_si256((__m256i*)(ry+j+w+k),_mm256_min_epi32(ry_,ry2));
          __m256i lz2=_mm256_load_si256((__m256i*)(lz+j+w+k));
          _mm256_store_si256((__m256i*)(lz+j+w+k),_mm256_max_epi32(lz_,lz2));
          __m256i rz2=_mm256_load_si256((__m256i*)(rz+j+w+k));
          _mm256_store_si256((__m256i*)(rz+j+w+k),_mm256_min_epi32(rz_,rz2));
        }
      }
    }
    for(int i=0;i<(1<<s);i+=8){
      __m256i lx2=_mm256_load_si256((__m256i*)(lx+i));
      __m256i rx2=_mm256_load_si256((__m256i*)(rx+i));
      _mm256_store_si256((__m256i*)(rx+i),_mm256_max_epi32(lx2,rx2));
      __m256i ly2=_mm256_load_si256((__m256i*)(ly+i));
      __m256i ry2=_mm256_load_si256((__m256i*)(ry+i));
      _mm256_store_si256((__m256i*)(ry+i),_mm256_max_epi32(ly2,ry2));
      __m256i lz2=_mm256_load_si256((__m256i*)(lz+i));
      __m256i rz2=_mm256_load_si256((__m256i*)(rz+i));
      _mm256_store_si256((__m256i*)(rz+i),_mm256_max_epi32(lz2,rz2));
    }
  }
  template<int s>
  void init(const PartialVector<Rect3d<T>>&a,T xlen,T ylen,T zlen){
    for(int i=0;i<(1<<s);i++){
      lx[i]=0;
      rx[i]=xlen;
      ly[i]=0;
      ry[i]=ylen;
      lz[i]=0;
      rz[i]=zlen;
    }
    for(int i=0;i<s;i++)for(int j=0;j<(1<<s);j++)if(j>>i&1)apply(j,a[i]);
    for(int i=0;i<(1<<s);i++){
      if(rx[i]<lx[i])rx[i]=lx[i];
      if(ry[i]<ly[i])ry[i]=ly[i];
      if(rz[i]<lz[i])rz[i]=lz[i];
    }
  }
  template<int s=n>
  __attribute__((target("avx2")))
  T3 solve(const PartialVector<Rect3d<T>>&a,T xlen,T ylen,T zlen){
    if constexpr(s>=0){
      if(s>a.size())return solve<s-1>(a,xlen,ylen,zlen);
      else{
        if constexpr(s==0)return T3(xlen)*T3(ylen)*T3(zlen);
        else if constexpr(s==1)return T3(xlen)*T3(ylen)*T3(zlen)-a[0].template area<T3>();
        else if constexpr(s==2)return T3(xlen)*T3(ylen)*T3(zlen)-a[0].template area<T3>()-a[1].template area<T3>()+(a[0]&a[1]).template area<T3>();
        else{
          if constexpr(std::numeric_limits<T>::digits<=32)init_simd32<s>(a,xlen,ylen,zlen);
          else init<s>(a,xlen,ylen,zlen);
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