#pragma once
#include<vector>
#include<array>
#include<limits>
#include<tuple>
#include<cassert>
#include<algorithm>
#include<numeric>
#include "../math/util.hpp"
template<typename I,typename M>
struct kdTree{
private:
  using S=typename M::M1::S;
  using F=typename M::M2::S;
  struct Rectangle{
    I lx,rx,ly,ry;
    Rectangle(){}
    Rectangle(I x,I y):lx(x),rx(x+1),ly(y),ry(y+1){}
    Rectangle(I lx,I rx,I ly,I ry):lx(lx),rx(rx),ly(ly),ry(ry){}
    template<int mask>
    constexpr bool contains(const Rectangle&r)const{
      if constexpr(mask==0)return r.lx<=lx&rx<=r.rx&r.ly<=ly&ry<=r.ry;
      else if constexpr(mask==1)return rx<=r.rx&r.ly<=ly&ry<=r.ry;
      else if constexpr(mask==2)return r.lx<=lx&r.ly<=ly&ry<=r.ry;
      else if constexpr(mask==3)return r.ly<=ly&ry<=r.ry;
      else if constexpr(mask==4)return r.lx<=lx&rx<=r.rx&ry<=r.ry;
      else if constexpr(mask==5)return rx<=r.rx&ry<=r.ry;
      else if constexpr(mask==6)return r.lx<=lx&ry<=r.ry;
      else if constexpr(mask==7)return ry<=r.ry;
      else if constexpr(mask==8)return r.lx<=lx&rx<=r.rx&r.ly<=ly;
      else if constexpr(mask==9)return rx<=r.rx&r.ly<=ly;
      else if constexpr(mask==10)return r.lx<=lx&r.ly<=ly;
      else if constexpr(mask==11)return r.ly<=ly;
      else if constexpr(mask==12)return r.lx<=lx&rx<=r.rx;
      else if constexpr(mask==13)return rx<=r.rx;
      else if constexpr(mask==14)return r.lx<=lx;
    }
    template<int mask>
    constexpr bool disjoint(const Rectangle&r)const{;
      if constexpr(mask==0)return rx<r.lx|r.rx<lx|ry<r.ly|r.ry<ly;
      else if constexpr(mask==1)return r.rx<lx|ry<r.ly|r.ry<ly;
      else if constexpr(mask==2)return rx<r.lx|ry<r.ly|r.ry<ly;
      else if constexpr(mask==3)return ry<r.ly|r.ry<ly;
      else if constexpr(mask==4)return rx<r.lx|r.rx<lx|r.ry<ly;
      else if constexpr(mask==5)return r.rx<lx|r.ry<ly;
      else if constexpr(mask==6)return rx<r.lx|r.ry<ly;
      else if constexpr(mask==7)return r.ry<ly;
      else if constexpr(mask==8)return rx<r.lx|r.rx<lx|ry<r.ly;
      else if constexpr(mask==9)return r.rx<lx|ry<r.ly;
      else if constexpr(mask==10)return rx<r.lx|ry<r.ly;
      else if constexpr(mask==11)return ry<r.ly;
      else if constexpr(mask==12)return rx<r.lx|r.rx<lx;
      else if constexpr(mask==13)return r.rx<lx;
      else if constexpr(mask==14)return rx<r.lx;
    }
    template<int mask>
    constexpr bool contains(const std::pair<I,I>&xy)const{
      if constexpr(mask==0)return lx<=xy.first&xy.first<=rx&ly<=xy.second&xy.second<=ry;
      else if constexpr(mask==1)return xy.first<=rx&ly<=xy.second&xy.second<=ry;
      else if constexpr(mask==2)return lx<=xy.first&ly<=xy.second&xy.second<=ry;
      else if constexpr(mask==3)return ly<=xy.second&xy.second<=ry;
      else if constexpr(mask==4)return lx<=xy.first&xy.first<=rx&xy.second<=ry;
      else if constexpr(mask==5)return xy.first<=rx&xy.second<=ry;
      else if constexpr(mask==6)return lx<=xy.first&xy.second<=ry;
      else if constexpr(mask==7)return xy.second<=ry;
      else if constexpr(mask==8)return lx<=xy.first&xy.first<=rx&ly<=xy.second;
      else if constexpr(mask==9)return xy.first<=rx&ly<=xy.second;
      else if constexpr(mask==10)return lx<=xy.first&ly<=xy.second;
      else if constexpr(mask==11)return ly<=xy.second;
      else if constexpr(mask==12)return lx<=xy.first&xy.first<=rx;
      else if constexpr(mask==13)return xy.first<=rx;
      else if constexpr(mask==14)return lx<=xy.first;
    }
  };
  static constexpr S act(S x,F f,int sz){
    if constexpr(requires(){M::act(x,f,sz);})return M::act(x,f,sz);
    else return M::act(x,f);
  }
  struct node{
    Rectangle rect;
    S val;
    F lazy;
    bool flag;
    int sz;
    node():rect(),val(M::M1::e()),lazy(M::M2::e()),flag(false),sz(0){}
  };
  static constexpr int block_size=8;
  static constexpr int inf=std::numeric_limits<I>::max();
  struct Block{
    std::array<std::pair<I,I>,block_size>xy;
    std::array<S,block_size>dat;
    unsigned active;
    inline void propagate(const F&f){
      int i=0;
      unsigned m=active;
      while(m){
        if(m&1)dat[i]=act(dat[i],f,1);
        i++;
        m>>=1;
      }
    }
    template<int mask>
    inline void apply(const Rectangle&r,const F&f){
      int i=0;
      unsigned m=active;
      while(m){
        if((m&1)&&r.template contains<mask>(xy[i]))dat[i]=act(dat[i],f,1);
        i++;
        m>>=1;
      }
    }
    template<int mask>
    inline S prod(const Rectangle&r){
      S res=M::M1::e();
      int i=0;
      unsigned m=active;
      while(m){
        if((m&1)&&r.template contains<mask>(xy[i]))res=M::M1::op(res,dat[i]);
        i++;
        m>>=1;
      }
      return res;
    }
    inline S all_prod()const{
      S a=M::M1::e(),b=M::M1::e(),c=M::M1::e(),d=M::M1::e();
      for(int i=0;i<block_size;i+=4){
        a=M::M1::op(a,dat[i]);
        b=M::M1::op(b,dat[i+1]);
        c=M::M1::op(c,dat[i+2]);
        d=M::M1::op(d,dat[i+3]);
      }
      return M::M1::op(M::M1::op(a,b),M::M1::op(c,d));
    }
    Block():xy{},dat{M::M1::e()},active(0){}
  };
  int n,z,log2n;
  std::vector<node>dat;
  std::vector<std::pair<int,int>>pos;
  std::vector<Block>block;
  inline void propagate(int i,F f){
    dat[i].val=act(dat[i].val,f,dat[i].sz);
    dat[i].lazy=M::M2::op(dat[i].lazy,f);
    dat[i].flag=true;
  }
  inline void push(int i){
    if(dat[i].flag){
      propagate(i*2,dat[i].lazy);
      propagate(i*2+1,dat[i].lazy);
      dat[i].lazy=M::M2::e();
      dat[i].flag=false;
    }
  }
  inline void update(int i){dat[i].val=M::M1::op(dat[i*2].val,dat[i*2+1].val);}
  template<bool splitx,int mask>
  S prod_rec(int id,const Rectangle&r){
    if constexpr(mask==15)return dat[id].val;
    else{
      if(dat[id].rect.template contains<mask>(r))return dat[id].val;
      if(dat[id].rect.template disjoint<mask>(r))return M::M1::e();
      if(id>=z){
        if(dat[id].flag){
          block[id-z].propagate(dat[id].lazy);
          dat[id].lazy=M::M2::e();
          dat[id].flag=false;
        }
        return block[id-z].template prod<mask>(r);
      }
      else{
        push(id);
        if constexpr(splitx){
          if(r.rx<dat[id*2+1].rect.lx)return prod_rec<0,mask>(id*2,r);
          else if(dat[id*2].rect.rx<r.lx)return prod_rec<0,mask>(id*2+1,r);
          else return M::M1::op(prod_rec<0,mask|2>(id*2,r),prod_rec<0,mask|1>(id*2+1,r));
        }
        else{
          if(r.ry<dat[id*2+1].rect.ly)return prod_rec<1,mask>(id*2,r);
          else if(dat[id*2].rect.ry<r.ly)return prod_rec<1,mask>(id*2+1,r);
          else return M::M1::op(prod_rec<1,mask|8>(id*2,r),prod_rec<1,mask|4>(id*2+1,r));
        }
      }
    }
  }
  template<bool splitx,int mask>
  void apply_rec(int id,const Rectangle&r,F f){
    if constexpr(mask==15)return propagate(id,f);
    else{
      if(dat[id].rect.template contains<mask>(r))return propagate(id,f);
      if(dat[id].rect.template disjoint<mask>(r))return;
      if(id>=z){
        if(dat[id].flag){
          block[id-z].propagate(dat[id].lazy);
          dat[id].lazy=M::M2::e();
          dat[id].flag=false;
        }
        block[id-z].template apply<mask>(r,f);
        dat[id].val=block[id-z].all_prod();
      }
      else{
        push(id);
        if constexpr(splitx){
          if(r.rx<dat[id*2+1].rect.lx)apply_rec<0,mask>(id*2,r,f);
          else if(dat[id*2].rect.rx<r.lx)apply_rec<0,mask>(id*2+1,r,f);
          else apply_rec<0,mask|2>(id*2,r,f),apply_rec<0,mask|1>(id*2+1,r,f);
        }
        else{
          if(r.ry<dat[id*2+1].rect.ly)apply_rec<1,mask>(id*2,r,f);
          else if(dat[id*2].rect.ry<r.ly)apply_rec<1,mask>(id*2+1,r,f);
          else apply_rec<1,mask|8>(id*2,r,f),apply_rec<1,mask|4>(id*2+1,r,f);
        }
        update(id);
      }
    }
  }
public:
  kdTree(){}
  kdTree(std::vector<std::tuple<I,I,S>>init,std::vector<bool>active):n(init.size()),z(ceil_pow2((n+block_size-1)/block_size)),log2n(msb(z)),dat(z*2),pos(n),block(z){
    assert(init.size()==active.size());
    std::vector<int>idx(n);
    std::iota(idx.begin(),idx.end(),0);
    std::vector<std::pair<int,int>>lr(z*2);
    lr[1]=std::make_pair(0,n);
    for(int i=1;i<z;i++){
      auto [l,r]=lr[i];
      int m=(l+r)/2;
      if(msb(i)%2==0){
        std::nth_element(idx.begin()+l,idx.begin()+m,idx.begin()+r,[&](int lhs,int rhs){
          const auto&[x1,y1,v1]=init[lhs];
          const auto&[x2,y2,v2]=init[rhs];
          if(x1!=x2)return x1<x2;
          else return y1<y2;
        });
      }
      else{
        std::nth_element(idx.begin()+l,idx.begin()+m,idx.begin()+r,[&](int lhs,int rhs){
          const auto&[x1,y1,v1]=init[lhs];
          const auto&[x2,y2,v2]=init[rhs];
          if(y1!=y2)return y1<y2;
          else return x1<x2;
        });
      }
      lr[i*2]=std::make_pair(l,m);
      lr[i*2+1]=std::make_pair(m,r);
    }
    for(int i=z;i<z*2;i++){
      int len=lr[i].second-lr[i].first;
      if(lr[i].first!=lr[i].second){
        auto&[lx,rx,ly,ry]=dat[i].rect;
        lx=ly=std::numeric_limits<I>::max();
        rx=ry=std::numeric_limits<I>::min();
        for(int j=0;j<len;j++){
          int id=idx[lr[i].first+j];
          auto [x,y,v]=init[id];
          block[i-z].xy[j]=std::make_pair(x,y);
          block[i-z].dat[j]=std::get<2>(init[id]);
          if(active[id]){
            block[i-z].active|=unsigned(1)<<j;
            dat[i].sz++;
          }
          dat[i].val=M::M1::op(dat[i].val,v);
          pos[id]=std::make_pair(i-z,j);
          if(lx>x)lx=x;
          if(rx<x)rx=x;
          if(ly>y)ly=y;
          if(ry<y)ry=y;
        }
      }
    }
    for(int i=z;--i;){
      update(i);
      if(lr[i].first+1==lr[i].second){
        dat[i].rect=dat[i*2+1].rect;
        dat[i].sz=dat[i*2+1].sz;
        continue;
      }
      const auto&[lx1,rx1,ly1,ry1]=dat[i*2].rect;
      const auto&[lx2,rx2,ly2,ry2]=dat[i*2+1].rect;
      dat[i].rect=Rectangle(std::min(lx1,lx2),std::max(rx1,rx2),std::min(ly1,ly2),std::max(ry1,ry2));
      dat[i].sz=dat[i*2].sz+dat[i*2+1].sz;
    }
  }
  void set(int i,S v){
    auto [p,j]=pos[i];
    for(int j=log2n;j>=1;j--)push((p+z)>>j);
    block[p].propagate(dat[p+z].lazy);
    dat[p+z].lazy=M::M2::e();
    dat[p+z].flag=false;
    block[p].dat[j]=v;
    if(block[p].active>>j&1){
      dat[p+z].val=block[p].all_prod();
      p+=z;
      while(p>>=1)update(p);
    }
    else{
      block[p].active|=unsigned(1)<<j;
      dat[p+z].val=block[p].all_prod();
      p+=z;
      dat[p].sz++;
      while(p>>=1){
        dat[p].sz++;
        update(p);
      }
    }
  }
  void deactivate(int i){
    auto [p,j]=pos[i];
    if(block[p].active>>j&1){
      for(int j=log2n;j>=1;j--)push((p+z)>>j);
      block[p].propagate(dat[p+z].lazy);
      dat[p+z].lazy=M::M2::e();
      dat[p+z].flag=false;
      block[p].active^=unsigned(1)<<j;
      block[p].dat[j]=M::M1::e();
      dat[p+z].val=block[p].all_prod();
      p+=z;
      dat[p].sz--;
      while(p>>=1){
        dat[p].sz--;
        update(p);
      }
    }
  }
  S prod(I lx,I rx,I ly,I ry){
    assert(lx<=rx);
    assert(ly<=ry);
    if(lx==rx||ly==ry)return M::M1::e();
    return prod_rec<1,0>(1,Rectangle(lx,rx-1,ly,ry-1));
  }
  void apply(I lx,I rx,I ly,I ry,F f){
    assert(lx<=rx);
    assert(ly<=ry);
    if(lx<rx&&ly<ry)apply_rec<1,0>(1,Rectangle(lx,rx-1,ly,ry-1),f);
  }
  S all_prod()const{return dat[1];}
};