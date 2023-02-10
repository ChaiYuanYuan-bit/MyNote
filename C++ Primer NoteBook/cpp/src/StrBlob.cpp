#include "StrBlob.hpp"

StrBlob::StrBlob()
{
    data = std::make_shared<std::vector<std::string>>();
    std::cout << "StrBlob()" << std::endl;
}
StrBlob::StrBlob(StrBlob &stb)
{
    std::cout << "StrBlob(StrBlob& stb)" << std::endl;
}
StrBlob::StrBlob(std::initializer_list<std::string> i1)
try : data(std::make_shared<std::vector<std::string>>(i1))
{
}
catch (const std::bad_alloc &e)
{
    std::cout << e.what() << std::endl;
}
void StrBlob::check(size_type i, const std::string &msg) const
{
    if (i >= data->size())
        throw std::out_of_range(msg);
}
std::string &StrBlob::front() const
{
    check(0, "front on empty StrBlob");
    return data->front();
}

std::string &StrBlob::back() const
{
    check(0, "back on empty StrBlob");
    return data->back();
}
void StrBlob::pop_back()
{
    check(0, "pop_back on empty StrBlob");
    data->pop_back();
}
StrBlobPtr StrBlob::begin() const
{
    return StrBlobPtr(*this);
}
StrBlobPtr StrBlob::end() const
{
    auto ret = StrBlobPtr(*this, data->size());
    return ret;
}
std::shared_ptr<std::vector<std::string>> StrBlobPtr::check(std::size_t i, const std::string &msg) const
{
    auto ret = wptr.lock();
    if (!ret)
        throw std::runtime_error("unbound StrBlobPtr");
    if (i >= ret->size())
        throw std::out_of_range(msg);
    return ret;
}

std::string &StrBlobPtr::deref() const
{
    auto p = check(curr, "dereference past end");
    return (*p)[curr];
}

StrBlobPtr &StrBlobPtr::incr()
{
    check(curr, "increment past end of StrBlobPtr");
    ++curr;
    return *this;
}
bool eq(const StrBlobPtr &lhs, const StrBlobPtr &rhs)
{
    auto lp = lhs.wptr.lock(), rp = rhs.wptr.lock();
    if (lp == rp)
        return (!lp || lhs.curr == rhs.curr);
    else
        return false;
}