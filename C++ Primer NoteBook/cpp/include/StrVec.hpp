#pragma once
#ifndef StrVec_H
#define StrVec_H

#include <string>
#include <memory>
#include <iostream>
#include <algorithm>

class StrVec
{
public:
    StrVec() : elements(nullptr), first_free(nullptr), cap(nullptr){};
    StrVec(const StrVec &);
    StrVec(StrVec &&) noexcept;
    StrVec &operator=(StrVec &&) noexcept;
    std::string &operator[](std::size_t n) { return elements[n]; };
    const std::string &operator[](std::size_t n) const { return elements[n]; };
    ~StrVec();
    void push_back(const std::string &);
    std::size_t size() const { return first_free - elements; };
    std::size_t capacity() const { return cap - elements; };
    std::string *begin() const { return elements; };
    std::string *end() const { return first_free; };

private:
    static std::allocator<std::string> alloc; //此句只是声明，但并未定义变量
    void chk_n_alloc();
    std::pair<std::string *, std::string *> alloc_n_copy(const std::string *, const std::string *);
    void free();
    void reallocate();
    std::string *elements;
    std::string *first_free; //指向最后一个元素之后的位置
    std::string *cap;        //指向最后一个内存空间
};

#endif