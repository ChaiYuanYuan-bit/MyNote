#ifndef QUOTE_H
#define QUOTE_H

#include <string>
#include <iostream>

class Quote
{
public:
    Quote() = default;
    Quote(const Quote &rhs) = default;
    Quote(Quote &&rhs) noexcept;
    Quote &operator=(const Quote &) { return *this; };
    Quote &operator=(Quote &&) noexcept { return *this; };
    Quote(const std::string &book, double sales_price) : bookNo(book), price(sales_price) {}
    //定义虚拷贝
    virtual Quote *clone() const & { return new Quote(*this); }       //左值引用
    virtual Quote *clone() && { return new Quote(std::move(*this)); } //右值引用
    std::string isbn() const { return bookNo; }
    virtual double net_price(std::size_t n) const { return n * price; };
    virtual ~Quote() = default;

private:
    std::string bookNo = "";

protected:
    double price = 0.0;
};

// class Disc_quote : public Quote
// {
// public:
//     using Quote::Quote;
//     Disc_quote() = default;
//     Disc_quote(const std::string &book, double p, std::size_t qty, double disc) : Quote(book, p), quantity(qty), discount(disc) {}
//     double net_price(std::size_t n) const = 0;

// protected:
//     std::size_t quantity = 0; //折扣适用的购买数量
//     double discount = 0.0;    //折扣额度
// };

class Bulk_quote : public Quote
{
public:
    Bulk_quote() = default;

    Bulk_quote(const Bulk_quote &rhs) : Quote(rhs), quantity(rhs.quantity), discount(rhs.discount){};
    // Bulk_quote(Bulk_quote &&rhs) : Quote(rhs){};
    Bulk_quote(Bulk_quote &&rhs) = default;
    Bulk_quote &operator=(const Bulk_quote &) { return *this; };
    Bulk_quote &operator=(Bulk_quote &&) noexcept { return *this; };
    Bulk_quote(const std::string &book, double p, std::size_t qty, double disc) : Quote(book, p), quantity(qty), discount(disc){};
    double net_price(std::size_t) const override;
    Bulk_quote *clone() const & { return new Bulk_quote(*this); }       //左值引用
    Bulk_quote *clone() && { return new Bulk_quote(std::move(*this)); } //右值引用
    ~Bulk_quote(){};

protected:
    std::size_t quantity = 0; //折扣适用的购买数量
    double discount = 0.0;    //折扣额度
};

// class Limit_quote : public Disc_quote
// {
// public:
//     Limit_quote() = default;
//     Limit_quote(const std::string &book, double p, std::size_t qty, double disc) : Disc_quote(book, p, qty, disc){};
//     double net_price(std::size_t) const override;
// };
#endif