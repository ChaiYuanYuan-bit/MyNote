#ifndef RTTI_EXP
#define RTTI_EXP

#include <typeinfo>
#include <cstdlib>

class RTTI_Base
{
    friend bool operator==(RTTI_Base &lhs, RTTI_Base &rhs);

public:
protected:
    virtual bool equal(const RTTI_Base &rhs) const;
};

class RTTI_Derived
{
public:
protected:
    bool equal(const RTTI_Base &rhs) const;
};

#endif