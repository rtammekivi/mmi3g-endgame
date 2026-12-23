/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Z16hbListLowerBoundI16SGMapScaledIndex23CGMapScaledIndexCompareEiPKT_iRS3_T0_=0x09274754 __fpscr_values=0x09a61230 */
#include "CHBSortedList.h"

struct SGMapScaledIndex {
    float m_key;
    int m_value;
};

struct CGMapScaledIndexCompare {
    CGMapScaledIndexCompare() {}
    CGMapScaledIndexCompare(const CGMapScaledIndexCompare &) {}
    int operator()(const SGMapScaledIndex &a, const SGMapScaledIndex &b) const
    {
        if (a.m_key > b.m_key)
            return -1;
        return b.m_key > a.m_key;
    }
};

template int hbListLowerBound(const SGMapScaledIndex *values, int count, const SGMapScaledIndex &value, CGMapScaledIndexCompare compare);
