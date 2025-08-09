#pragma once
#include "parse.h"
#include "serialize.h"
#include "types.h"
#include <functional>
#include <string>
#include <type_traits>
#include <vector>

class Solution; // forward

using Handler = std::function<std::string(Solution &, const JValue &)>;

// ---------- fromJ specializations ----------
template <typename T> T fromJ(const JValue &); // primary (undefined -> compile error)

template <> inline int fromJ<int>(const JValue &v)
{
    return asInt(v);
}
template <> inline bool fromJ<bool>(const JValue &v)
{
    return asBool(v);
}
template <> inline std::string fromJ<std::string>(const JValue &v)
{
    return asString(v);
}
template <> inline std::vector<int> fromJ<std::vector<int>>(const JValue &v)
{
    return asVecInt(v);
}
template <> inline std::vector<std::string> fromJ<std::vector<std::string>>(const JValue &v)
{
    return asVecString(v);
}
template <> inline std::vector<std::vector<int>> fromJ<std::vector<std::vector<int>>>(const JValue &v)
{
    return asVecVecInt(v);
}
template <> inline std::vector<std::vector<char>> fromJ<std::vector<std::vector<char>>>(const JValue &v)
{
    return asGridChar(v);
}
template <> inline ListNode *fromJ<ListNode *>(const JValue &v)
{
    return asList(v);
}
template <> inline TreeNode *fromJ<TreeNode *>(const JValue &v)
{
    return asTree(v);
}

// ---------- toStr specializations ----------
template <typename T> std::string toStr(const T &); // primary (undefined -> compile error)

template <> inline std::string toStr<int>(const int &x)
{
    return outInt(x);
}
template <> inline std::string toStr<bool>(const bool &b)
{
    return outBool(b);
}
template <> inline std::string toStr<std::string>(const std::string &s)
{
    return outString(s);
}
template <> inline std::string toStr<std::vector<int>>(const std::vector<int> &a)
{
    return outVecInt(a);
}
template <> inline std::string toStr<std::vector<std::string>>(const std::vector<std::string> &a)
{
    return outVecString(a);
}
template <> inline std::string toStr<std::vector<std::vector<int>>>(const std::vector<std::vector<int>> &a)
{
    return outVecVecInt(a);
}
template <> inline std::string toStr<std::vector<std::vector<char>>>(const std::vector<std::vector<char>> &g)
{
    return outGridChar(g);
}

// IMPORTANT: match primary’s parameter type (const T&) → ListNode* const&, TreeNode* const&
template <> inline std::string toStr<ListNode *>(ListNode *const &head)
{
    std::string s = outList(head);
    freeList(head);
    return s;
}
template <> inline std::string toStr<TreeNode *>(TreeNode *const &root)
{
    std::string s = outTree(root);
    freeTree(root);
    return s;
}

// ---------- helpers ----------
template <typename T> using Decay = typename std::decay<T>::type;

inline std::vector<JValue> expectArgs(const JValue &v, size_t n)
{
    auto a = asArray(v);
    if (a.size() != n)
        throw std::runtime_error("wrong #args");
    return a;
}

// ---------- binders for 0..3 args ----------
template <typename Ret> Handler make0(Ret (Solution::*mf)())
{
    return [mf](Solution &s, const JValue &v) -> std::string {
        (void)v;
        Ret r = (s.*mf)();
        return toStr<Decay<Ret>>(r);
    };
}
template <typename Ret, typename A1> Handler make1(Ret (Solution::*mf)(A1))
{
    return [mf](Solution &s, const JValue &v) -> std::string {
        Decay<A1> a1 = fromJ<Decay<A1>>(v);
        Ret r = (s.*mf)(a1);
        return toStr<Decay<Ret>>(r);
    };
}
template <typename Ret, typename A1, typename A2> Handler make2(Ret (Solution::*mf)(A1, A2))
{
    return [mf](Solution &s, const JValue &v) -> std::string {
        auto a = expectArgs(v, 2);
        Decay<A1> a1 = fromJ<Decay<A1>>(a[0]);
        Decay<A2> a2 = fromJ<Decay<A2>>(a[1]);
        Ret r = (s.*mf)(a1, a2);
        return toStr<Decay<Ret>>(r);
    };
}
template <typename Ret, typename A1, typename A2, typename A3> Handler make3(Ret (Solution::*mf)(A1, A2, A3))
{
    return [mf](Solution &s, const JValue &v) -> std::string {
        auto a = expectArgs(v, 3);
        Decay<A1> a1 = fromJ<Decay<A1>>(a[0]);
        Decay<A2> a2 = fromJ<Decay<A2>>(a[1]);
        Decay<A3> a3 = fromJ<Decay<A3>>(a[2]);
        Ret r = (s.*mf)(a1, a2, a3);
        return toStr<Decay<Ret>>(r);
    };
}
