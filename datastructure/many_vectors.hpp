#pragma once
#include<iostream>
#include<vector>
template<typename T>
struct PartialVector{
  std::vector<T>*buf;
  int l,r,cap;
  PartialVector():buf(nullptr),l(-1),r(-1),cap(-1){}
  PartialVector(std::vector<T>&buf_,int l_,int r_):buf(&buf_),l(l_),r(r_),cap(r-l){}
  T&operator[](int i){return buf->operator[](l+i);}
  const T& operator[](int i)const{return buf->operator[](l+i);}
  typename std::vector<T>::iterator begin(){return buf->begin()+l;}
  typename std::vector<T>::iterator end(){return buf->begin()+r;}
  typename std::vector<T>::const_iterator begin()const{return buf->begin()+l;}
  typename std::vector<T>::const_iterator end()const{return buf->begin()+r;}
  int size()const{return r-l;}
  bool empty()const{return l==r;}
  void pop_back(){r--;}
  void push_back(T x){buf->operator[](r++)=x;}
  void clear(){r=l;}
  void resize(int n){r=l+n;}
  friend std::istream &operator>>(std::istream&is,PartialVector&rhs){
    for(int i=0;i<rhs.size();i++)is>>rhs[i];
    return is;
  }
  friend std::ostream &operator<<(std::ostream&os,const PartialVector&rhs){
    os<<'{';
    for(int i=0;i<rhs.size();i++)os<<rhs[i]<<",}"[i+1==rhs.size()];
    if(rhs.size()==0)os<<'}';
    return os;
  }
};
template<typename T>
struct ManyVectors{
private:
  std::vector<T>buf;
  long long sum=0;
public:
  ManyVectors(){}
  PartialVector<T>allocate(int n){
    sum+=n;
    int l=buf.size();
    int r=l+n;
    buf.resize(r);
    return PartialVector<T>(buf,l,r);
  }
  PartialVector<T>allocate(const std::vector<T>&a){
    sum+=a.size();
    int l=buf.size();
    int r=buf.size()+a.size();
    buf.resize(r);
    std::copy(a.begin(),a.end(),buf.begin()+l);
    return PartialVector<T>(buf,l,r);
  }
  void reserve(int n){buf.reserve(n);}
  void back(int n){buf.resize(buf.size()-n);}
  ~ManyVectors(){
    std::cerr<<"total allocate:"<<sum<<std::endl;
    std::cerr<<"capacity:"<<buf.capacity()<<std::endl;
  }
};