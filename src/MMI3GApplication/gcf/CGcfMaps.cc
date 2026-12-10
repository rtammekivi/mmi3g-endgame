/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringD1Ev=0x08077774 _ZN11CGcfPendingC1Ev=0x08f71b80 _ZN15CGcfHandlerPairC1ERK9CHBStringRKP16CGcfEventHandler=0x08f71e4c _ZN15CGcfHandlerPairD1Ev=0x08f71e74 _ZN15CGcfPendingPairC1ERKiRK11CGcfPending=0x08f71e8c _ZN15CGcfPendingPairD1Ev=0x08f71ea8 _Z12hbLowerBoundI15CGcfHandlerPair10CHBCompareIS0_EEiPKT_iRS4_RKT0_=0x08f7292c _ZNK13CHBSortedListI15CGcfHandlerPair10CHBCompareIS0_EE4findERKS0_=0x08f729a0 _ZNK13CHBSortedListI15CGcfHandlerPair10CHBCompareIS0_EE7indexOfERKS0_=0x08f729f4 _ZN13CHBSortedListI15CGcfHandlerPair10CHBCompareIS0_EE6insertERKS0_=0x08f72d34 _Z12hbLowerBoundI15CGcfPendingPair10CHBCompareIS0_EEiPKT_iRS4_RKT0_=0x08f72aac _ZNK13CHBSortedListI15CGcfPendingPair10CHBCompareIS0_EE4findERKS0_=0x08f72f48 _ZNK13CHBSortedListI15CGcfPendingPair10CHBCompareIS0_EE7indexOfERKS0_=0x08f72f9c _ZN13CHBSortedListI15CGcfPendingPair10CHBCompareIS0_EE6insertERKS0_=0x08f73518 _ZN10CHBCompareI15CGcfHandlerPairEC1ERKS1_=0x08f72908 _ZN10CHBCompareI15CGcfPendingPairEC1ERKS1_=0x08f72f38 _ZN7CHBListI15CGcfHandlerPairE6insertEiiPKS0_=0x08f72bcc _ZN7CHBListI15CGcfHandlerPairEixEi=0x08f7201c _ZN7CHBListI15CGcfPendingPairE6insertEiiPKS0_=0x08f733b0 _ZN7CHBListI15CGcfPendingPairEixEi=0x08f72054 _ZNK10CHBCompareI15CGcfHandlerPairE7compareERKS0_S3_=0x08f72918 _ZNK10CHBCompareI15CGcfPendingPairE7compareERKS0_S3_=0x08f72a90 _ZNK7CHBListI15CGcfHandlerPairEixEi=0x08f71fcc _ZNK7CHBListI15CGcfPendingPairEixEi=0x08f7208c */
#include "CGcfApiBase.h"

struct CGcfHandlerPair {
    CGcfHandlerPair(const CHBString &key, CGcfEventHandler *const &value);
    ~CGcfHandlerPair();

    CHBString key;
    CGcfEventHandler *value;
};

struct CGcfPendingPair {
    CGcfPendingPair(const int &key, const CGcfPending &value);
    ~CGcfPendingPair();

    int key;
    CGcfPending value;
};

template <class T> struct CHBCompare {
    CHBCompare(const CHBCompare &compare);
    int compare(const T &a, const T &b) const;
};

template <class T, class C> int hbLowerBound(const T *first, int n, const T &value, const C &compare)
{
    int pos = 0;
    while (n > 0) {
        int half = n / 2;
        int next = half;
        if (compare.compare(first[pos + half], value) > 0) {
            next++;
            n -= next;
            pos += next;
            next = n;
        }
        n = next;
    }
    return pos;
}

template <class T, class C> class CHBSortedList {
public:
    int find(const T &value) const;
    int indexOf(const T &value) const;
    int insert(const T &value);

protected:
    CHBList<T> m_list;
    int m_multi;
    C m_compare;
};

template <class T, class C> int CHBSortedList<T, C>::find(const T &value) const
{
    C compare(m_compare);
    int n = m_list.m_count;
    return hbLowerBound(n > 0 ? &m_list[0] : 0, n, value, compare);
}

template <class T, class C> int CHBSortedList<T, C>::insert(const T &value)
{
    int inserted = 0;
    int pos = find(value);
    if (m_multi || pos >= m_list.m_count || m_compare.compare(m_list[pos], value) != 0) {
        m_list.insert(pos, 1, &value);
        inserted = 1;
    }
    return inserted;
}

template <class T, class C> int CHBSortedList<T, C>::indexOf(const T &value) const
{
    int pos = find(value);
    if (pos >= m_list.m_count || m_compare.compare(m_list[pos], value) != 0)
        pos = -1;
    return pos;
}

template <> CHBCompare<CGcfHandlerPair>::CHBCompare(const CHBCompare &compare);
template <> int CHBCompare<CGcfHandlerPair>::compare(const CGcfHandlerPair &a, const CGcfHandlerPair &b) const;
template <> const CGcfHandlerPair &CHBList<CGcfHandlerPair>::operator[](int i) const;
template <> CGcfHandlerPair &CHBList<CGcfHandlerPair>::operator[](int i);
template <> void CHBList<CGcfHandlerPair>::insert(int index, int n, const CGcfHandlerPair *values);
template <> CHBCompare<CGcfPendingPair>::CHBCompare(const CHBCompare &compare);
template <> int CHBCompare<CGcfPendingPair>::compare(const CGcfPendingPair &a, const CGcfPendingPair &b) const;
template <> const CGcfPendingPair &CHBList<CGcfPendingPair>::operator[](int i) const;
template <> CGcfPendingPair &CHBList<CGcfPendingPair>::operator[](int i);
template <> void CHBList<CGcfPendingPair>::insert(int index, int n, const CGcfPendingPair *values);

template class CHBSortedList<CGcfHandlerPair, CHBCompare<CGcfHandlerPair> >;
template class CHBSortedList<CGcfPendingPair, CHBCompare<CGcfPendingPair> >;

int findHandlerPair(CGcfHandlerMap *map, const CGcfHandlerPair &pair) __asm__("FUN_08f729f4");
int findPendingPair(CGcfPendingMap *map, const CGcfPendingPair &pair) __asm__("FUN_08f72f9c");

int CGcfHandlerMap::find(const CHBString &key)
{
    return findHandlerPair(this, CGcfHandlerPair(key, 0));
}

int CGcfPendingMap::find(const int &key)
{
    return findPendingPair(this, CGcfPendingPair(key, CGcfPending()));
}
