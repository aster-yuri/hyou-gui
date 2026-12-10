#pragma once
#include <memory>
#include <type_traits>

// this is horrific

#define _CHAIN_DECL_0() 
#define _CHAIN_DECL_1(t1, n1) t1 n1
#define _CHAIN_DECL_2(t1, n1, t2, n2) t1 n1, t2 n2
#define _CHAIN_DECL_3(t1, n1, t2, n2, t3, n3) t1 n1, t2 n2, t3 n3

#define _CHAIN_CALL_0() 
#define _CHAIN_CALL_1(t1, n1) n1
#define _CHAIN_CALL_2(t1, n1, t2, n2) n1, n2
#define _CHAIN_CALL_3(t1, n1, t2, n2, t3, n3) n1, n2, n3

#define _GET_MACRO(_0, _1, _2, _3, _4, _5, _6, NAME, ...) NAME

#define _CHAIN_DECL(...) \
    _GET_MACRO(_0 __VA_OPT__(,) __VA_ARGS__, \
        _CHAIN_DECL_3, _ERR, _CHAIN_DECL_2, _ERR, _CHAIN_DECL_1, _ERR, _CHAIN_DECL_0)(__VA_ARGS__)

#define _CHAIN_CALL(...) \
    _GET_MACRO(_0 __VA_OPT__(,) __VA_ARGS__, \
        _CHAIN_CALL_3, _ERR, _CHAIN_CALL_2, _ERR, _CHAIN_CALL_1, _ERR, _CHAIN_CALL_0)(__VA_ARGS__)


#define CHAIN_RETURN() \
return std::static_pointer_cast<std::remove_reference_t<Self>>(self.shared_from_this())

#define CHAIN_FUNC(FuncName, ...) \
protected: \
void FuncName##Impl(_CHAIN_DECL(__VA_ARGS__)); \
public: \
template <typename Self> \
auto FuncName(this Self&& self __VA_OPT__(,) _CHAIN_DECL(__VA_ARGS__)) { \
    self.FuncName##Impl(_CHAIN_CALL(__VA_ARGS__)); \
    CHAIN_RETURN(); \
}