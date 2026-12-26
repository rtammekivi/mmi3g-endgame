#ifndef THBMAPCMP_HPP
#define THBMAPCMP_HPP

#include "framework/core/containers/THBPair.hpp"

template <class K, class V, class Compare>
class THBMapCmp
{
private:
    Compare mCmp;

public:
    THBMapCmp();
    THBMapCmp(THBMapCmp<K, V, Compare> const& src);
    ~THBMapCmp();
    THBMapCmp<K, V, Compare>& operator=(THBMapCmp<K, V, Compare> const& src);
    Int32 operator()(THBPair<K, V> const& x, THBPair<K, V> const& y) const;
};

template <class K, class V, class Compare>
THBMapCmp<K, V, Compare>::THBMapCmp()
{
}

template <class K, class V, class Compare>
THBMapCmp<K, V, Compare>::THBMapCmp(THBMapCmp<K, V, Compare> const& src)
    : mCmp(src.mCmp)
{
}

template <class K, class V, class Compare>
inline THBMapCmp<K, V, Compare>::~THBMapCmp()
{
}

template <class K, class V, class Compare>
THBMapCmp<K, V, Compare>& THBMapCmp<K, V, Compare>::operator=(THBMapCmp<K, V, Compare> const& src)
{
    mCmp = src.mCmp;
    return *this;
}

template <class K, class V, class Compare>
Int32 THBMapCmp<K, V, Compare>::operator()(THBPair<K, V> const& x, THBPair<K, V> const& y) const
{
    return mCmp(x.getKey(), y.getKey());
}

#endif
