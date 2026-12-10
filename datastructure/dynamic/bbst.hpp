#pragma once
#include<concepts>
namespace bbst{
template<typename T>
concept np=requires(T x){
  requires std::same_as<decltype(x->left),decltype(x->right)>;
};
template<typename T>
using element_type=typename decltype([]{
  if constexpr(std::is_pointer_v<T>)return std::type_identity<std::remove_pointer_t<T>>{};
  else return std::type_identity<typename T::element_type>{};
}())::type;
}