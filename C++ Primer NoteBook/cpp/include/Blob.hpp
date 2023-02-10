#ifndef BLOB_H
#define BLOB_H

#include <vector>
#include <memory>
#include <string>
template <typename>
class Blob_Ptr;
template <typename>
class Blob;

template <typename T>
bool operator==(const Blob<T> &, const Blob_Ptr<T> &);

template <typename T>
class Blob
{
    template <typename X>
    friend class Blob_Ptr;
    friend bool operator==<T>(const Blob<T> &, const Blob_Ptr<T> &);

public:
    typedef T value_type;
    typedef typename std::vector<T>::size_type size_type;
    Blob() : data(std::make_shared<std::vector<T>>()) {}
    Blob(std::initializer_list<T> il) : data(std::make_shared<std::vector<T>>(il)) {}
    size_type size() const { return data->size(); }
    void push_back(const T &t) { data->push_back(t); }
    // void push_back(T &&t) { data->push_back(std::move(t)); }
    void pop_back(const T &t);
    T &front();
    T &back();
    static int cnt;
    // T &operator[](size_type i);

private:
    std::shared_ptr<std::vector<T>> data;
    void check(size_type i, const std::string &msg) const;
};

template <typename T>
void Blob<T>::check(size_type i, const std::string &msg) const
{
    if (i >= data->size())
        throw std::out_of_range(msg);
}

template <typename T>
T &Blob<T>::front()
{
    check(0, "front on empty Blob");
    return data->front();
}

template <typename T>
T &Blob<T>::back()
{
    check(0, "back on empty Blob");
    return data->back();
}
template <typename T>
void Blob<T>::pop_back(const T &t)
{
    check(0, "pop_back on empty Blob");
    data->pop_back();
}

template <typename X>
class Blob_Ptr
{
};
#endif