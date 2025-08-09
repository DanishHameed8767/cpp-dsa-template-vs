#include "framework/parse.h"
#include "framework/registry.h" // now brings binders + Solution
#include <bits/stdc++.h>

using namespace std;

static inline string trim(const string &s)
{
    size_t i = s.find_first_not_of(" \t\r\n");
    if (i == string::npos)
        return "";
    size_t j = s.find_last_not_of(" \t\r\n");
    return s.substr(i, j - i + 1);
}

static string readMethodFromConfig(const string &path)
{
    ifstream f(path);
    if (!f)
        return "";
    string m;
    getline(f, m);
    return trim(m);
}

int main(int argc, char **argv)
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string method;
    for (int i = 1; i < argc; ++i)
    {
        string a = argv[i];
        if (a.rfind("--method=", 0) == 0)
            method = a.substr(9);
    }
    if (method.empty())
        method = readMethodFromConfig("config/method.txt");
    if (method.empty())
    {
        cerr << "No method specified. Use --method=NAME or set config/method.txt\n";
        return 1;
    }

    const string inPath = "io/input.txt";
    const string outPath = "io/output.txt";

    ifstream fin(inPath);
    if (!fin)
    {
        cerr << "Could not open " << inPath << "\n";
        return 1;
    }
    ofstream fout(outPath);
    if (!fout)
    {
        cerr << "Could not open " << outPath << " for writing\n";
        return 1;
    }

    Registry R;
    registerAll(R);
    auto it = R.find(method);
    if (it == R.end())
    {
        cerr << "Method '" << method << "' not found in registry.\n";
        cerr << "Add it in src/framework/registry.h\n";
        return 1;
    }
    Handler run = it->second;

    Solution sol;
    string line;
    int cases = 0, ok = 0;
    while (getline(fin, line))
    {
        line = trim(line);
        if (line.empty())
            continue;
        try
        {
            Cursor c{&line};
            JValue v = parseValue(c);
            string out = run(sol, v);
            fout << out << "\n";
            ++ok;
        }
        catch (const exception &e)
        {
            cerr << "Skip line (parse/call error): " << e.what() << " | " << line << "\n";
        }
        ++cases;
    }
    cerr << "Done. Cases: " << cases << ", OK: " << ok << "\n";
    return 0;
}
