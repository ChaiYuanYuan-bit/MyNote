#ifndef SALE_DATA_H
#define SALE_DATA_H

#include <string>
#include <iostream>
#include <stdexcept>
class Sales_Data;
void print(std::ostream &os, const Sales_Data &rhs);
std::istream &operator>>(std::istream &is, Sales_Data &rhs);
std::ostream &operator<<(std::ostream &os, const Sales_Data &rhs);
// template <class T>
// class std::hash;
class Sales_Data
{
    friend bool operator<(const Sales_Data &s1, const Sales_Data &s2);
    // friend class std::hash<Sales_Data>;

public:
    friend void print(std::ostream &os, const Sales_Data &rhs);
    friend std::istream &operator>>(std::istream &is, Sales_Data &rhs);
    friend std::ostream &operator<<(std::ostream &os, const Sales_Data &rhs);
    Sales_Data() : cnt(0), revenue(0.0), bookno(""){};
    Sales_Data(const Sales_Data &s) : bookno(s.bookno), revenue(s.revenue), cnt(s.cnt){};
    Sales_Data &operator=(const Sales_Data &s);
    Sales_Data(const std::string &s, unsigned n, double r) : bookno(s), cnt(n), revenue(r){};
    Sales_Data(std::istream &is);
    const std::string &isbn() const { return bookno; }
    Sales_Data &operator+=(const Sales_Data &rhs);
    Sales_Data operator+(const Sales_Data &rhs);
    // unsigned cnt;
    // double revenue;
    // std::string bookno;

private:
    unsigned cnt;
    double revenue;
    std::string bookno;
};
// namespace std
// {
//     template <>
//     struct hash<Sales_Data>
//     {
//         typedef size_t result_type;
//         typedef Sales_Data argument_type;
//         size_t operator()(const Sales_Data &s) const;
//     };

//     size_t hash<Sales_Data>::operator()(const Sales_Data &s) const
//     {
//         return hash<string>()(s.bookno) ^
//                hash<unsigned>()(s.cnt) ^
//                hash<double>()(s.revenue);
//     }
// } //关闭std命名空间

class out_of_stock : public std::runtime_error
{
public:
    explicit out_of_stock(const std::string &s) : std::runtime_error(s) {}
};

class isbn_mismatch : public std::logic_error
{
public:
    explicit isbn_mismatch(const std::string &s) : std::logic_error(s) {}
    isbn_mismatch(const std::string &s, const std::string lhs, std::string rhs) : std::logic_error(s), lhs(lhs), rhs(rhs) {}
    const std::string lhs, rhs;
};
#endif