#pragma once
#include "types.h"
#include <sstream>
#include <string>
#include <vector>

inline std::string outInt(int x)
{
    return std::to_string(x);
}
inline std::string outBool(bool b)
{
    return b ? "true" : "false";
}
inline std::string outString(const std::string &s)
{
    std::ostringstream os;
    os << '"';
    for (char c : s)
    {
        if (c == '"' || c == '\\')
            os << '\\';
        os << c;
    }
    os << '"';
    return os.str();
}
template <class T> inline std::string outVec(const std::vector<T> &a, std::string (*elem)(const T &))
{
    std::ostringstream os;
    os << '[';
    for (size_t i = 0; i < a.size(); ++i)
    {
        if (i)
            os << ',';
        os << elem(a[i]);
    }
    os << ']';
    return os.str();
}
inline std::string outVecInt(const std::vector<int> &a)
{
    return outVec<int>(a, [](const int &x) { return std::to_string(x); });
}
inline std::string outVecString(const std::vector<std::string> &a)
{
    return outVec<std::string>(a, [](const std::string &s) { return outString(s); });
}
inline std::string outVecVecInt(const std::vector<std::vector<int>> &a)
{
    return outVec<std::vector<int>>(a, [](const std::vector<int> &v) { return outVecInt(v); });
}
inline std::string outGridChar(const std::vector<std::vector<char>> &g)
{
    std::vector<std::string> rows;
    rows.reserve(g.size());
    for (auto &r : g)
        rows.emplace_back(r.begin(), r.end());
    return outVec<std::string>(rows, [](const std::string &s) { return outString(s); });
}
inline std::string outList(ListNode *head)
{
    return outVecInt(listToVector(head));
}
inline std::string outTree(TreeNode *root)
{
    std::vector<std::string> vs;
    std::vector<TreeNode *> q;
    q.push_back(root);
    for (size_t i = 0; i < q.size(); ++i)
    {
        auto n = q[i];
        if (n)
        {
            vs.push_back(std::to_string(n->val));
            q.push_back(n->left);
            q.push_back(n->right);
        }
        else
            vs.push_back("null");
    }
    while (!vs.empty() && vs.back() == "null")
        vs.pop_back();
    return outVec<std::string>(vs, [](const std::string &s) { return s; });
}
