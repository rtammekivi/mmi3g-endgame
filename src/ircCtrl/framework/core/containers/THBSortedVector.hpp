#ifndef THBSORTEDVECTOR_HPP
#define THBSORTEDVECTOR_HPP

#include "framework/core/base/HBSearch.hpp"
#include "framework/core/containers/THBVector.hpp"

template <class T, class Compare>
class THBSortedVector
{
private:
    THBVector<T> mVector;
    bool mDuplicatesAllowed;
    Compare mCmp;

public:
    THBSortedVector(bool duplicatesAllowed);
    ~THBSortedVector();
    Int32 find(T const& t) const;
    Int32 lower_bound(T const& t) const;
    Int32 size() const;
    T const& get(int pos) const;

private:
    THBSortedVector(THBSortedVector<T, Compare> const&);
    THBSortedVector<T, Compare>& operator=(THBSortedVector<T, Compare> const&);
};

template <class T, class Compare>
THBSortedVector<T, Compare>::THBSortedVector(bool duplicatesAllowed)
    : mVector(), mDuplicatesAllowed(duplicatesAllowed), mCmp()
{
}

template <class T, class Compare>
THBSortedVector<T, Compare>::~THBSortedVector()
{
}

template <class T, class Compare>
Int32 THBSortedVector<T, Compare>::find(T const& t) const
{
    Int32 pos = lower_bound(t);
    bool elementIsEqual = pos < mVector.size() && mCmp(mVector.get(pos), t) == 0;
    if (!elementIsEqual)
    {
        pos = -1;
    }
    return pos;
}

template <class T, class Compare>
Int32 THBSortedVector<T, Compare>::lower_bound(T const& t) const
{
    return HBAlgorithm::lowerBound(mVector.size() > 0 ? &mVector.front() : 0, mVector.size(), t, mCmp);
}

template <class T, class Compare>
inline Int32 THBSortedVector<T, Compare>::size() const
{
    return mVector.size();
}

template <class T, class Compare>
inline T const& THBSortedVector<T, Compare>::get(int pos) const
{
    return mVector.get(pos);
}

#endif
