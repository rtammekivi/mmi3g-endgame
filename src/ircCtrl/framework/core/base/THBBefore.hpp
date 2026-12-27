#ifndef THBBEFORE_HPP
#define THBBEFORE_HPP

#include "framework/core/base/HBTypes.h"

template <class T>
class THBBefore
{
public:
    THBBefore();
    THBBefore(THBBefore<T> const& src);
    ~THBBefore();
    THBBefore<T>& operator=(THBBefore<T> const& src);
    Int32 operator()(T const& x, T const& y) const;
};

template <class T>
inline THBBefore<T>::THBBefore()
{
}

template <class T>
inline THBBefore<T>::THBBefore(THBBefore<T> const&)
{
}

template <class T>
inline THBBefore<T>::~THBBefore()
{
}

template <class T>
inline THBBefore<T>& THBBefore<T>::operator=(THBBefore<T> const&)
{
    return *this;
}

template <class T>
inline Int32 THBBefore<T>::operator()(T const& x, T const& y) const
{
    return x > y ? -1 : (y > x ? 1 : 0);
}

#endif
