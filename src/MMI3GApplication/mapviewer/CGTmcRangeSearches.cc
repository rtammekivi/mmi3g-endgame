/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CGTmcRowRangeC1ERKS_=0x0923b4b4 _ZN13CGTmcRowRangeD1Ev=0x0808b128 _Z16hbListLowerBoundI13CGTmcRowRangei19CGCompareTmcRowKeysEiPKT_iRKT0_T1_=0x093497ac _Z16hbListUpperBoundI13CGTmcRowRangei19CGCompareTmcRowKeysEiPKT_iRKT0_T1_=0x0934983c _Z16hbListUpperBoundI16CGTmcMessageItem20CGCompareTmcMessagesEiPKT_iRS3_T0_=0x0934d9c4 */
#include "CHBSortedList.h"

struct CGTmcRowRange {
    CGTmcRowRange(const CGTmcRowRange &other);
    ~CGTmcRowRange();

    unsigned short m_key;
    short m_value;
};

struct CGCompareTmcRowKeys {
    int operator()(CGTmcRowRange row, int key) const __asm__("FUN_093496ca");
};

template <class T, class K, class C> int hbListLowerBound(const T *values, int count, const K &key, C compare)
{
    int first = 0;
    while (count > 0) {
        int half = count / 2;
        int rest = half;
        if (compare(values[first + half], key) > 0) {
            rest++;
            count -= rest;
            first += rest;
            rest = count;
        }
        count = rest;
    }
    return first;
}

template <class T, class K, class C> int hbListUpperBound(const T *values, int count, const K &key, C compare)
{
    int first = 0;
    while (count > 0) {
        int half = count / 2;
        int rest = half;
        if (compare(values[first + half], key) >= 0) {
            rest++;
            count -= rest;
            first += rest;
            rest = count;
        }
        count = rest;
    }
    return first;
}

template <class T, class C> int hbListUpperBound(const T *values, int count, const T &value, C compare)
{
    int first = 0;
    while (count > 0) {
        int half = count / 2;
        int rest = half;
        if (compare(values[first + half], value) >= 0) {
            rest++;
            count -= rest;
            first += rest;
            rest = count;
        }
        count = rest;
    }
    return first;
}

struct CGTmcMessageItem {
    char m_code[5];
    int m_value;
};

bool isGreater(const CGTmcMessageItem *a, const CGTmcMessageItem *b) __asm__("FUN_093498cc");

struct CGCompareTmcMessages {
    CGCompareTmcMessages() {}
    CGCompareTmcMessages(const CGCompareTmcMessages &) {}
    int operator()(const CGTmcMessageItem &a, const CGTmcMessageItem &b) const
    {
        return isGreater(&a, &b) ? -1 : isGreater(&b, &a) ? 1 : 0;
    }
};

template int hbListLowerBound<CGTmcRowRange, int, CGCompareTmcRowKeys>(const CGTmcRowRange *values, int count,
                                                                       const int &key, CGCompareTmcRowKeys compare);
template int hbListUpperBound<CGTmcRowRange, int, CGCompareTmcRowKeys>(const CGTmcRowRange *values, int count,
                                                                       const int &key, CGCompareTmcRowKeys compare);
template int hbListUpperBound<CGTmcMessageItem, CGCompareTmcMessages>(const CGTmcMessageItem *values, int count,
                                                                      const CGTmcMessageItem &value,
                                                                      CGCompareTmcMessages compare);
