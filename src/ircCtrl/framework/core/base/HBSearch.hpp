#ifndef HBSEARCH_HPP
#define HBSEARCH_HPP

#include "framework/core/base/HBTypes.h"

namespace HBAlgorithm
{
template <class T, class V, class Compare>
Int32 lowerBound(T const* p, int len, V const& v, Compare cmp)
{
    Int32 lowerIdx = 0;
    Int32 newLen;
    while (len > 0)
    {
        newLen = len / 2;
        if (cmp(p[lowerIdx + newLen], v) > 0)
        {
            ++newLen;
            lowerIdx += newLen;
            newLen = len - newLen;
        }
        len = newLen;
    }
    return lowerIdx;
}
}

#endif
