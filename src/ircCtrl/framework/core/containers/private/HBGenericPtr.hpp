#ifndef HBGENERICPTR_HPP
#define HBGENERICPTR_HPP

#include <new>
#include "framework/core/containers/private/CHBHashArrayImpl.hpp"

namespace HBGenericPtr
{
template <class T>
CHBHashArrayItem::tType copy(T const& x)
{
    CHBHashArrayItem::tType p = 0;
    if (sizeof(T) > sizeof(CHBHashArrayItem::tType))
    {
        p = new T(x);
    }
    else
    {
        new (&p) T(x);
    }
    return p;
}

template <class T>
void clear(T& x)
{
    T* p = &x;
    if (sizeof(T) > sizeof(CHBHashArrayItem::tType))
    {
        delete p;
    }
    else
    {
        p->~T();
        p = 0;
    }
}

template <class T>
CHBHashArrayItem::tType cast(T const& x)
{
    if (sizeof(T) > sizeof(CHBHashArrayItem::tType))
    {
        return const_cast<T*>(&x);
    }
    else
    {
        return *reinterpret_cast<CHBHashArrayItem::tType const*>(&x);
    }
}

template <class T>
T& getRef(T const*, CHBHashArrayItem::tType& p)
{
    if (sizeof(T) > sizeof(CHBHashArrayItem::tType))
    {
        return *static_cast<T*>(p);
    }
    else
    {
        return *reinterpret_cast<T*>(&p);
    }
}

template <class T>
T const& getConstRef(T const*, CHBHashArrayItem::tType const& p)
{
    if (sizeof(T) > sizeof(CHBHashArrayItem::tType))
    {
        return *static_cast<T const*>(p);
    }
    else
    {
        return *reinterpret_cast<T const*>(&p);
    }
}

template <class T>
Int32 getTypeId(T const*)
{
    return 0;
}
}

#endif
