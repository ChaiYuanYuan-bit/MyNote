#include "Quote.hpp"

Quote::Quote(Quote &&rhs) noexcept
{
    bookNo = rhs.bookNo;
    price = rhs.price;
}

double Bulk_quote::net_price(size_t cnt) const
{
    if (cnt >= quantity)
    {
        std::cout << std::endl;
        std::cout << "Using discount: " << discount << std::endl;
        return cnt * (1 - discount) * price;
    }
    else
    {
        std::cout << std::endl;
        std::cout << "Can not use discount: " << discount << ". Because cnt < " << quantity << std::endl;
        return cnt * price;
    }
}

// double Limit_quote::net_price(size_t cnt) const
// {
//     if (cnt <= quantity)
//     {
//         std::cout << std::endl;
//         std::cout << "Using discount: " << discount << std::endl;
//         return cnt * (1 - discount) * price;
//     }
//     else
//     {
//         std::cout << std::endl;
//         std::cout << "Can not use discount: " << discount << ". Because cnt > " << quantity << std::endl;
//         return cnt * price;
//     }
// }