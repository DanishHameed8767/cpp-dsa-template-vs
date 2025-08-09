#pragma once
#include <cctype>
#include <cmath> // llround
#include <optional>
#include <stdexcept>
#include <string>
#include <variant>
#include <vector>

#include "types.h"

// ---------- JSON-ish value model ----------

struct JNull
{
};

struct JValue; // forward
using JArray = std::vector<JValue>;
using JVariant = std::variant<JNull, double, bool, std::string, JArray>;

// Make JValue a thin wrapper around std::variant to avoid self-referential typedef issues.
struct JValue : JVariant
{
    using JVariant::JVariant; // inherit constructors
    JValue(const JVariant &v) : JVariant(v)
    {
    }
    JValue(JVariant &&v) : JVariant(std::move(v))
    {
    }
};

// helpers to access the underlying std::variant in a way IntelliSense/compilers like
inline JVariant &asVariant(JValue &v)
{
    return static_cast<JVariant &>(v);
}
inline const JVariant &asVariant(const JValue &v)
{
    return static_cast<const JVariant &>(v);
}
inline JVariant *asVariant(JValue *v)
{
    return static_cast<JVariant *>(v);
}
inline const JVariant *asVariant(const JValue *v)
{
    return static_cast<const JVariant *>(v);
}

// ---------- trivial cursor-based parser ----------

struct Cursor
{
    const std::string *s;
    size_t i = 0;
};

static void ws(Cursor &c)
{
    while (c.i < c.s->size() && std::isspace((unsigned char)(*c.s)[c.i]))
        ++c.i;
}
static bool match(Cursor &c, char ch)
{
    ws(c);
    if (c.i < c.s->size() && (*c.s)[c.i] == ch)
    {
        ++c.i;
        return true;
    }
    return false;
}

static std::string parseString(Cursor &c)
{
    ws(c);
    if (c.i >= c.s->size() || (*c.s)[c.i] != '"')
        throw std::runtime_error("expected string");
    ++c.i;
    std::string out;
    while (c.i < c.s->size())
    {
        char ch = (*c.s)[c.i++];
        if (ch == '"')
            break;
        if (ch == '\\')
        {
            if (c.i >= c.s->size())
                throw std::runtime_error("bad escape");
            char e = (*c.s)[c.i++];
            if (e == '"' || e == '\\' || e == '/')
                out.push_back(e);
            else if (e == 'b')
                out.push_back('\b');
            else if (e == 'f')
                out.push_back('\f');
            else if (e == 'n')
                out.push_back('\n');
            else if (e == 'r')
                out.push_back('\r');
            else if (e == 't')
                out.push_back('\t');
            else
                throw std::runtime_error("unsupported escape");
        }
        else
        {
            out.push_back(ch);
        }
    }
    return out;
}

static double parseNumber(Cursor &c)
{
    ws(c);
    size_t start = c.i;
    if (c.i < c.s->size() && (((*c.s)[c.i] == '+') || ((*c.s)[c.i] == '-')))
        ++c.i;
    while (c.i < c.s->size() && std::isdigit((unsigned char)(*c.s)[c.i]))
        ++c.i;
    if (c.i < c.s->size() && (*c.s)[c.i] == '.')
    {
        ++c.i;
        while (c.i < c.s->size() && std::isdigit((unsigned char)(*c.s)[c.i]))
            ++c.i;
    }
    return std::stod(c.s->substr(start, c.i - start));
}

static JValue parseValue(Cursor &c); // fwd

static std::vector<JValue> parseArray(Cursor &c)
{
    ws(c);
    if (!match(c, '['))
        throw std::runtime_error("expected [");
    std::vector<JValue> a;
    ws(c);
    if (match(c, ']'))
        return a;
    while (true)
    {
        a.push_back(parseValue(c));
        ws(c);
        if (match(c, ']'))
            break;
        if (!match(c, ','))
            throw std::runtime_error("expected ,");
    }
    return a;
}

static JValue parseLiteral(Cursor &c, const std::string &lit, JValue v)
{
    ws(c);
    if (c.i + lit.size() <= c.s->size() && c.s->substr(c.i, lit.size()) == lit)
    {
        c.i += lit.size();
        return v;
    }
    throw std::runtime_error("bad literal");
}

static JValue parseValue(Cursor &c)
{
    ws(c);
    if (c.i >= c.s->size())
        throw std::runtime_error("eof");
    char ch = (*c.s)[c.i];
    if (ch == '[')
        return JValue(parseArray(c));
    if (ch == '"')
        return JValue(parseString(c));
    if (ch == 't')
        return parseLiteral(c, "true", JValue(true));
    if (ch == 'f')
        return parseLiteral(c, "false", JValue(false));
    if (ch == 'n')
        return parseLiteral(c, "null", JValue(JNull{}));
    return JValue(parseNumber(c)); // number
}

// ---------- Converters to concrete C++ types ----------

inline int asInt(const JValue &v)
{
    if (auto p = std::get_if<double>(&asVariant(v)))
        return (int)llround(*p);
    throw std::runtime_error("expected int");
}
inline bool asBool(const JValue &v)
{
    if (auto p = std::get_if<bool>(&asVariant(v)))
        return *p;
    if (auto d = std::get_if<double>(&asVariant(v)))
        return (*d) != 0.0;
    throw std::runtime_error("expected bool");
}
inline std::string asString(const JValue &v)
{
    if (auto p = std::get_if<std::string>(&asVariant(v)))
        return *p;
    throw std::runtime_error("expected string");
}
inline std::vector<JValue> asArray(const JValue &v)
{
    if (auto p = std::get_if<JArray>(&asVariant(v)))
        return *p;
    throw std::runtime_error("expected array");
}

template <class T, class F> inline std::vector<T> mapArray(const JValue &v, F f)
{
    auto a = asArray(v);
    std::vector<T> out;
    out.reserve(a.size());
    for (auto &x : a)
        out.push_back(f(x));
    return out;
}

inline std::vector<int> asVecInt(const JValue &v)
{
    return mapArray<int>(v, asInt);
}
inline std::vector<std::string> asVecString(const JValue &v)
{
    return mapArray<std::string>(v, asString);
}
inline std::vector<std::vector<int>> asVecVecInt(const JValue &v)
{
    return mapArray<std::vector<int>>(v, asVecInt);
}

inline std::vector<std::vector<char>> asGridChar(const JValue &v)
{
    if (auto arr = std::get_if<JArray>(&asVariant(v)))
    {
        std::vector<std::vector<char>> out;
        out.reserve(arr->size());
        for (auto &row : *arr)
        {
            if (auto s = std::get_if<std::string>(&asVariant(row)))
            {
                out.push_back(std::vector<char>(s->begin(), s->end()));
            }
            else
            {
                // allow [['a','b'], ...] form
                auto r = mapArray<char>(row, [](const JValue &t) -> char {
                    if (auto ss = std::get_if<std::string>(&asVariant(t)))
                        return ss->empty() ? '\0' : (*ss)[0];
                    if (auto d = std::get_if<double>(&asVariant(t)))
                        return (char)llround(*d);
                    throw std::runtime_error("expected char");
                });
                out.push_back(std::move(r));
            }
        }
        return out;
    }
    throw std::runtime_error("expected char grid");
}

inline std::vector<std::optional<int>> asLevelOrder(const JValue &v)
{
    auto a = asArray(v);
    std::vector<std::optional<int>> out;
    out.reserve(a.size());
    for (auto &x : a)
    {
        if (std::holds_alternative<JNull>(asVariant(x)))
            out.push_back(std::nullopt);
        else
            out.push_back(asInt(x));
    }
    return out;
}

inline ListNode *asList(const JValue &v)
{
    return buildList(asVecInt(v));
}
inline TreeNode *asTree(const JValue &v)
{
    return buildTree(asLevelOrder(v));
}
