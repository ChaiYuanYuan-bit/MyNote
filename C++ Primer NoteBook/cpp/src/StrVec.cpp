#include "StrVec.hpp"

std::allocator<std::string> StrVec::alloc; //全局变量必须在类外定义

StrVec::StrVec(const StrVec &s)
{
    auto newdata = alloc_n_copy(s.begin(), s.end());
    elements = newdata.first;
    first_free = cap = newdata.second;
}

StrVec::StrVec(StrVec &&s) noexcept : elements(s.elements), first_free(s.first_free), cap(s.cap)
{
    s.elements = s.first_free = s.cap = nullptr;
}
StrVec &StrVec ::operator=(StrVec &&s) noexcept
{
    auto data = alloc_n_copy(s.begin(), s.end());
    free();
    elements = data.first;
    first_free = cap = data.second;
    return *this;
}
void StrVec::push_back(const std::string &s)
{
    // std::cout << "start to check..." << std::endl;
    chk_n_alloc();
    // std::cout << "start to construct" << std::endl;
    alloc.construct(first_free++, s);
}
void StrVec::chk_n_alloc()
{
    if (size() == capacity())
        reallocate();
}
std::pair<std::string *, std::string *> StrVec::alloc_n_copy(const std::string *b, const std::string *e)
{
    auto data = alloc.allocate(e - b);
    return {data, std::uninitialized_copy(b, e, data)};
}

void StrVec::free()
{
    if (elements)
    {
        // for (auto p = first_free; p != elements;)
        //     alloc.destroy(--p);
        // alloc.deallocate(elements, cap - elements);
        for_each(first_free, elements, [](const std::string &s)
                 { alloc.destroy(&s); });
        alloc.deallocate(elements, cap - elements);
    }
}
void StrVec::reallocate()
{
    auto newcapacity = size() ? 2 * size() : 1;
    auto first = alloc.allocate(newcapacity);
    //将数据从旧的内存移动到新内存
    // auto dest = newdata;  //指向新数组中下一个空闲位置
    // auto elem = elements; //指向旧下一个元素
    // for (size_t i = 0; i != size(); ++i)
    //     alloc.construct(dest++, std::move(*elem++));
    auto last = std::uninitialized_copy(std::make_move_iterator(begin()), std::make_move_iterator(end()), first);
    free();
    elements = first;
    // first_free = dest;
    first_free = last;
    cap = elements + newcapacity;
    // std::cout << "reallocate()";
}
StrVec::~StrVec()
{
    free();
}