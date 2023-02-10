#ifndef BAKSET_H
#define BASKET_H

#include <set>
#include <memory>
#include <iostream>
#include "Quote.hpp"

class Basket
{
public:
    void add_item(const std::shared_ptr<Quote> &sale) { items.insert(sale); };
    void add_item(const Quote &sale)
    {
        items.insert(std::shared_ptr<Quote>(sale.clone()));
    };
    void add_item(Quote &&sale) { items.insert(std::shared_ptr<Quote>(std::move(sale).clone())); };
    double total_receipt(std::ostream &os) const;

private:
    double print_total(std::ostream &os, const Quote &item, size_t n) const;
    static bool compare(const std::shared_ptr<Quote> &lhs, const std::shared_ptr<Quote> &rhs) { return lhs->isbn() < rhs->isbn(); };
    std::multiset<std::shared_ptr<Quote>, decltype(compare) *> items{compare}; //元素按照从小到大排序
};

#endif