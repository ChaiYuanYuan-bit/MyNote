#ifndef StrBlob_H
#define StrBlob_H

#include <iostream>
#include <memory>
#include <vector>
#include <stdexcept>

class StrBlobPtr;
class StrBlob
{
    friend class StrBlobPtr;

public:
    typedef std::vector<std::string>::size_type size_type;
    StrBlob();
    StrBlob(StrBlob &stb);
    explicit StrBlob(std::initializer_list<std::string> i1);
    size_type size() const
    {
        return data->size();
    } // const 类型成员函数，保证成员函数不修改类成员变量
    bool empty() const
    {
        return data->empty();
    }
    void push_back(const std::string &t)
    {
        data->push_back(t);
    }
    void pop_back();
    std::string &front() const;
    std::string &back() const;
    StrBlobPtr begin() const;
    StrBlobPtr end() const;

private:
    std::shared_ptr<std::vector<std::string>> data;
    void check(size_type i, const std::string &msg) const;
};

class StrBlobPtr
{
public:
    StrBlobPtr() : curr(0) {}
    StrBlobPtr(const StrBlob &a, size_t sz = 0) : wptr(a.data), curr(sz) {}
    std::string &deref() const;
    StrBlobPtr &incr();
    friend bool eq(const StrBlobPtr &lhs, const StrBlobPtr &rhs);

private:
    std::shared_ptr<std::vector<std::string>> check(std::size_t i, const std::string &msg) const;
    std::weak_ptr<std::vector<std::string>> wptr;
    std::size_t curr;
};
#endif
