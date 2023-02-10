#include "SalesData.hpp"

Sales_Data &Sales_Data::operator=(const Sales_Data &s)
{
    bookno = s.bookno;
    revenue = s.revenue;
    cnt = s.revenue;
    return *this;
}

Sales_Data &Sales_Data::operator+=(const Sales_Data &rhs)
{
    if (this->bookno != rhs.bookno)
        throw isbn_mismatch("WRONG ISBN", isbn(), rhs.isbn());
    this->revenue += rhs.revenue;
    this->cnt += rhs.cnt;
    return *this;
}

Sales_Data Sales_Data ::operator+(const Sales_Data &rhs)
{
    if (this->bookno != rhs.bookno)
        throw isbn_mismatch("WRONG ISBN", isbn(), rhs.isbn());
    Sales_Data temp;
    temp.bookno = this->bookno;
    temp.revenue = this->revenue + rhs.revenue;
    temp.cnt = this->cnt += rhs.cnt;
    return temp;
}

void print(std::ostream &os, const Sales_Data &rhs)
{
    os << "bookno: " << rhs.bookno << " cnt: " << rhs.cnt << " revenue: " << rhs.revenue << std::endl;
}
std::istream &operator>>(std::istream &is, Sales_Data &rhs)
{
    is >> rhs.bookno >> rhs.cnt >> rhs.cnt >> rhs.revenue;
    return is;
}
std::ostream &operator<<(std::ostream &os, const Sales_Data &rhs)
{
    os << "bookno: " << rhs.bookno << " cnt: " << rhs.cnt << " revenue: " << rhs.revenue;
    return os;
}

bool operator<(const Sales_Data &s1, const Sales_Data &s2)
{
    return s1.cnt < s2.cnt;
}
