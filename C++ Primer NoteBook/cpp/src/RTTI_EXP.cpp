#include "RTTI_EXP.hpp"

bool RTTI_Base::equal(const RTTI_Base &rhs) const
{
}

bool RTTI_Derived::equal(const RTTI_Base &rhs) const
{
}
bool operator==(RTTI_Base &lhs, RTTI_Base &rhs)
{
    return typeid(lhs) == typeid(rhs) && lhs.equal(rhs);
}