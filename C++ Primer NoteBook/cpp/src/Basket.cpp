#include "Basket.hpp"

double Basket::total_receipt(std::ostream &os) const
{
    double sum = 0;
    for (auto iter = items.cbegin(); iter != items.cend(); iter = items.upper_bound(*iter)) // upper_bound()会返回一个比指定元素大的元素的迭代器
    {
        sum += print_total(os, **iter, items.count(*iter));
    }
    os << "Total Sale: " << sum << "$" << std::endl;
    return sum;
}
double Basket::print_total(std::ostream &os, const Quote &item, size_t n) const
{
    double ret = item.net_price(n);
    os << "ISBN: " << item.isbn() << " # sold: " << n << " total due " << ret << "$" << std::endl;
    return ret;
}