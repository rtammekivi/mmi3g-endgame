#ifndef THBMAP_HPP
#define THBMAP_HPP

#include "framework/core/base/THBBefore.hpp"
#include "framework/core/containers/THBMapCmp.hpp"
#include "framework/core/containers/THBPair.hpp"
#include "framework/core/containers/THBSortedVector.hpp"

template <class K, class V, class Compare = THBBefore<K> >
class THBMap
{
private:
    THBSortedVector<THBPair<K, V>, THBMapCmp<K, V, Compare> > mSortedVector;

public:
    THBMap();
    ~THBMap();
    Int32 find(K const& key) const;
    Int32 size() const;
    THBPair<K, V> const& get(int const pos) const;
    V& getValue(int pos) const;
    THBPair<K, V> const& operator[](int pos) const;
    Int32 insert(K const& key, V const& value);
    bool remove(K const& key);

private:
    THBMap(THBMap<K, V, Compare> const&);
    THBMap<K, V, Compare>& operator=(THBMap<K, V, Compare> const&);
};

template <class K, class V, class Compare>
THBMap<K, V, Compare>::THBMap()
    : mSortedVector(false)
{
}

template <class K, class V, class Compare>
THBMap<K, V, Compare>::~THBMap()
{
}

template <class K, class V, class Compare>
Int32 THBMap<K, V, Compare>::find(K const& key) const
{
    return mSortedVector.find(THBPair<K, V>(key, V()));
}

template <class K, class V, class Compare>
inline Int32 THBMap<K, V, Compare>::size() const
{
    return mSortedVector.size();
}

template <class K, class V, class Compare>
THBPair<K, V> const& THBMap<K, V, Compare>::get(int const pos) const
{
    return mSortedVector.get(pos);
}

template <class K, class V, class Compare>
inline V& THBMap<K, V, Compare>::getValue(int pos) const
{
    return const_cast<THBPair<K, V>&>(mSortedVector.get(pos)).getValue();
}

template <class K, class V, class Compare>
inline THBPair<K, V> const& THBMap<K, V, Compare>::operator[](int pos) const
{
    return get(pos);
}

#endif
