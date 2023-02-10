#include <iostream>
#include <sstream>
#include <vector>
#include "stdlib.h"
#include <string>
// #include "Hello.hpp"
#include <algorithm>
#include <cstring>
#include <numeric>
#include <ctime>
#include <fstream>
#include <map>
#include <set>
#include <list>
#include <unordered_set>
#include <unordered_map>
#include <memory>
#include <cmath>
#include "Token.hpp"
// #include <cctype>
// #include <cstring>
// #include "StrBlob.hpp"
#include "TextQuery.hpp"
// #include "numbered.hpp"
// #include "Employee.hpp"
// #include "HasPtr.hpp"
#include <utility>
#include "SalesData.hpp"
#include <math.h>
#include <functional>
// #include "Quote.hpp"
// #include "Basket.hpp"
#include "Query_base.hpp"
#include "Blob.hpp"
#include <type_traits>
#include <regex>
#include <bitset>
#include <random>
#include <iomanip>
#include "Query_base.hpp"
#include "Screen.hpp"
using namespace std;
template <typename M>
void text_query()
{
    ifstream file("D:/Personal_Files/C++ Primer NoteBook/cpp/data/query_vec.txt");
    TextQuery tq(file);
    while (true)
    {
        cout << "enter word to look for, or q to quit: ";
        string s;
        if (!(cin >> s) || s == "q")
            break;
        print(cout, tq.query(s)) << endl;
    }
    // ifstream file("D:/Personal_Files/C++ Primer NoteBook/cpp/data/query_vec.txt");
    // TextQuery tq(file);
    // Query q = Query("fiery") & Query("bird") | Query("wind");
    // cout << "You are looking for: ";
    // auto result = q.eval(tq);
    // cout << q << endl;
    // print(cout, result);
}

template <typename T>
string debug_rep(const T &t)
{
    ostringstream ret;
    ret << t;
    return ret.str(); //返回ret绑定的string的一个副本
}

template <typename T>
string debug_rep(T *p)
{
    ostringstream ret;
    ret << "pointer: " << p;
    if (p)
        ret << " " << debug_rep(*p);
    else
        ret << "null_ptr";
    return ret.str();
}
template <typename T, typename... Args>
void fool(const T &t, const Args &...rest)
{
    cout << "Args类型参数有: " << sizeof...(Args) << "个" << endl;
    cout << "rest参数包的参数有: " << sizeof...(rest) << "个" << endl;
}

template <typename T>
ostream &print(ostream &os, const T &t)
{
    return os << t;
}

template <typename T, typename... Args>
ostream &print(ostream &os, const T &t, const Args &...rest)
{
    os << t << ",";
    return print(os, rest...);
}
template <typename T>
int compare(const T &p1, const T &p2)
{
    return 1;
}

template <>
int compare(const char *const &p1, const char *const &p2)
{
    return strcmp(p1, p2);
}
// typedef tuple<vector<Sales_Data>::size_type, vector<Sales_Data>::const_iterator, vector<Sales_Data>::const_iterator> matches;
// vector<matches> findBook(const vector<vector<Sales_Data>> &files, const string &book)
// {
//     vector<matches> ret;
//     for (auto it = files.cbegin(); it != files.cend(); ++it)
//     {
//         auto found = equal_range(it->cbegin(), it->cend(), book, [](const string &lhs, const string &rhs)
//                                  { return lhs < rhs; });
//         if (found.first != found.second)
//         {
//             ret.push_back(make_tuple(it - files.cbegin(), found.first, found.second));
//         }
//         return ret;
//     }
// }
// void reportResult(istream &in, ostream &os, const vector<vector<Sales_Data>> &files)
// {
//     string s;
//     while (in >> s)
//     {
//         auto trans = findBook(files, s);
//         if (trans.empty())
//         {
//             cout << s << " not found in any stores" << endl;
//             continue;
//         }
//         for (const auto &store : trans)
//         {
//             os << "store " << get<0>(store) << " sales: " << accumulate(get<1>(store), get<2>(store), Sales_Data(s, 0.0, 0.0))
//                << endl;
//         }
//     }
// }
void perfix_suffix()
{
    string pattern("[^c]ei");
    pattern = "[[:alnum:]]*" + pattern + "[[:alnum:]]*";
    regex r(pattern);
    string test_str = "hey read or write accordint to the type being handled.The input operators ignore whi";
    for (sregex_iterator it(test_str.begin(), test_str.end(), r), end; it != end; ++it)
    {
        auto pos = it->prefix().length();
        pos = pos > 40 ? pos - 40 : 0;
        cout << it->prefix().str().substr(pos) << "\n\t\t>>>" << it->str() << "<<<\t\t\n"
             << it->suffix().str().substr(0, 40) << endl;
    }
}

bool valid(const smatch &m)
{
    if (m[1].matched)
        return m[3].matched && (m[4].matched == 0 || m[4].str() == " ");
    else
        return !m[3].matched && m[4].str() == m[6].str();
}
void search_phone()
{
    string pattern2 = "([[:alnum:]]+)\\.(cpp|cxx|cc)$";
    regex r2(pattern2, regex::icase);
    string test_str2 = "main.cpp";
    smatch results;
    if (regex_search(test_str2, results, r2))
    {
        cout << results.str(0) << endl;
    }
    string number_p = "(\\()?(\\d{3})(\\))?([-. ]?)(\\d{3})([-. ]?)(\\d{4})"; // 1.左括号 2.区号 3. 右括号 4.可选间隔符 5.号码上三位 6.可选间隔符 7.后四位
    regex r3(number_p);
    smatch m;
    string s;
    string fmt = "$2.$5.$7";
    while (getline(cin, s))
    {
        for (sregex_iterator it(s.begin(), s.end(), r3), end_it; it != end_it; ++it)
        {
            if (valid(*it))
                cout << "valid: " << regex_replace(s, r3, fmt, std::regex_constants::format_no_copy) << endl;
            else
                cout << "not valid: " << it->str() << endl;
        }
    }
}
bool play(bool chess)
{
    return chess;
}

void bernoulli_play()
{
    string resp;
    default_random_engine e;
    bernoulli_distribution b;
    do
    {
        bool first = b(e);
        cout << "bool: " << first;
        cout << (first ? "we go frst" : "you go first") << endl;
        cout << (((play(first))) ? "sorry, you lost" : "congrats, you won") << endl;
        cout << "play angin? enter 'yes' or 'no'" << endl;
    } while (cin >> resp && resp[0] == 'y');
}

int reIO()
{
    fstream inout("D:/Personal_Files/C++ Primer NoteBook/cpp/data/iofile.txt", fstream::ate | fstream::in | fstream::out);
    if (!inout)
    {
        cerr << "Unable to open file!" << endl;
        return EXIT_FAILURE;
    }
    auto end_mark = inout.tellg();
    inout.seekg(0, fstream::beg);
    size_t cnt = 0;
    string line;
    while (inout && inout.tellg() != end_mark && getline(inout, line))
    {
        cnt += line.size() + 1;
        auto mark = inout.tellg();
        inout.seekp(0, fstream::end);
        inout << cnt;
        if (mark != end_mark)
            inout << " ";
        inout.seekg(mark);
    }
    inout.seekp(0, fstream::end);
    cout << "\n";
    return 0;
}

void *operator new(size_t size)
{
    cout << "using my operator new: " << endl;
    if (void *mem = malloc(size))
        return mem;
    else
        throw bad_alloc();
}

void operator delete(void *mem) noexcept
{
    free(mem);
}
class A
{
    virtual void play()
    {
        cout << "A";
    }
};
class B : public A
{
    void play() override
    {
        cout << "B";
    }
};

class C : public B
{
};
typedef int arry[5];
int main(int argc, char *argv[])
{
    char str[] = "abc";
    char *pt = "str";
    int i = 5;
    int *j = &i;
    cout << sizeof(*pt);
}