#pragma once
#ifndef HasPtr_H
#define HasPtr_H
#include <iostream>
#include <string>
#include <vector>

class HasPtr
{
public:
    friend void swap(HasPtr &lhs, HasPtr &rhs);
    friend bool operator<(const HasPtr &lhs, const HasPtr &rhs);
    friend void show(std::vector<HasPtr> &vec);
    HasPtr() = delete;
    HasPtr(const std::string &s = std::string()) : ps(new std::string(s)), i(0), use(new std::size_t(1)) {}
    //如果不写拷贝构造函数，而是使用合成拷贝构造函数，ps将直接等于hpt.ps，两个指针指向相同的地址，当hpt被析构时，ps会指向的对象为空，再次释放会导致二次delete，未定义。
    HasPtr(const HasPtr &hpt) : ps(hpt.ps), i(hpt.i), use(hpt.use)
    { 
        ++*use;
    };
    HasPtr &operator=(const HasPtr &hpt)
    {
        ++*hpt.use;
        if (--*use == 0)
        {
            delete ps;
            delete use;
        }
        ps = hpt.ps;
        use = hpt.use;
        i = hpt.i;
        return *this;
    };

    ~HasPtr()
    {
    }

private:
    std::string *ps;
    std::size_t *use;
    int i;
};

inline void swap(HasPtr &lhs, HasPtr &rhs)
{
    using std::swap;
    swap(lhs.ps, rhs.ps);
    swap(lhs.i, rhs.i);
    std::cout << "rhs and lhs has been swapped !";
}

bool operator<(const HasPtr &lhs, const HasPtr &rhs)
{
    return *lhs.ps < *rhs.ps;
}

void show(std::vector<HasPtr> &vec)
{
    for (auto &i : vec)
    {
        std::cout << *i.ps << std::endl;
    }
}
#endif