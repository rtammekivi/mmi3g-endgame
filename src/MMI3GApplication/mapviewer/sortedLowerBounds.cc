/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Z16hbListLowerBoundIj13CValueCompareIjEEiPKT_iRS3_T0_=0x0935ccc4 _Z16hbListLowerBoundI16CGSurfaceTexture11CKeyCompareIS0_EEiPKT_iRS4_T0_=0x0936063c _Z16hbListLowerBoundI22CGCityModelVertexRange11CKeyCompareIS0_EEiPKT_iRS4_T0_=0x09364c74 _Z16hbListLowerBoundI16CGCityModelLevel11CKeyCompareIS0_EEiPKT_iRS4_T0_=0x09365c94 _Z16hbListLowerBoundI13CGBufferEntry11CKeyCompareIS0_EEiPKT_iRS4_T0_=0x093c4144 _Z16hbListLowerBoundI15CGMapStyleEntry11CKeyCompareIS0_EEiPKT_iRS4_T0_=0x092747ac */
#include "CHBSortedList.h"

template <class T> struct CKeyCompare {
    int operator()(const T &a, const T &b) const
    {
        if (a.m_key > b.m_key)
            return -1;
        return a.m_key < b.m_key ? 1 : 0;
    }
};

template <class T> struct CValueCompare {
    int operator()(const T &a, const T &b) const
    {
        if (a > b)
            return -1;
        return a < b ? 1 : 0;
    }
};

struct CGSurfaceTexture {
    unsigned char m_key;
    char m_1[31];
};

struct CGCityModelVertexRange {
    unsigned m_key;
    int m_4[4];
};

struct CGCityModelLevel {
    int m_key;
    int m_4[2];
};

struct CGBufferEntry {
    unsigned m_key;
    int m_4;
};

struct CGMapStyleEntry {
    unsigned m_key;
    int m_4;
};

template int hbListLowerBound(const CGBufferEntry *, int, const CGBufferEntry &, CKeyCompare<CGBufferEntry>);
template int hbListLowerBound(const unsigned *, int, const unsigned &, CValueCompare<unsigned>);
template int hbListLowerBound(const CGSurfaceTexture *, int, const CGSurfaceTexture &, CKeyCompare<CGSurfaceTexture>);
template int hbListLowerBound(const CGCityModelVertexRange *, int, const CGCityModelVertexRange &,
                              CKeyCompare<CGCityModelVertexRange>);
template int hbListLowerBound(const CGCityModelLevel *, int, const CGCityModelLevel &, CKeyCompare<CGCityModelLevel>);
template int hbListLowerBound(const CGMapStyleEntry *, int, const CGMapStyleEntry &, CKeyCompare<CGMapStyleEntry>);
