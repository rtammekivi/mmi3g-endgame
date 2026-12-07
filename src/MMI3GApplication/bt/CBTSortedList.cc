/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZdaPv=0x0807e79c _Znaj=0x0807e760 _ZN13CHBSortedListI9E08f8a09c10CHBCompareIS0_EE6insertERKS0_=0x08f8a410 _ZN7CHBListI9E08f8a09cE6insertEiiPKS0_=0x08f8a2a8 _ZN7CHBListI9E08f8a09cEixEi=0x08f89fa4 _Z12hbLowerBoundI9E08f8a09c10CHBCompareIS0_EEiPKT_iRS4_RKT0_=0x08f8a09c _ZNK13CHBSortedListI9E08f8a09c10CHBCompareIS0_EE4findERKS0_=0x08f8a120 _ZNK13CHBSortedListI9E08f8a09c10CHBCompareIS0_EE7indexOfERKS0_=0x08f8a174 _ZN10CHBCompareI9E08f8a09cEC1ERKS1_=0x08f8a110 _ZNK7CHBListI9E08f8a09cEixEi=0x08f89f54 _ZNK10CHBCompareI9E08f8a09cE7compareERKS0_S3_=0x08f8a080 _ZN13CHBSortedListI9E08484ad810CHBCompareIS0_EE6insertERKS0_=0x08484e4c _ZN7CHBListI9E08484ad8E6insertEiiPKS0_=0x08484ce4 _ZN7CHBListI9E08484ad8EixEi=0x084849e0 _Z12hbLowerBoundI9E08484ad810CHBCompareIS0_EEiPKT_iRS4_RKT0_=0x08484ad8 _ZNK13CHBSortedListI9E08484ad810CHBCompareIS0_EE4findERKS0_=0x08484b5c _ZNK13CHBSortedListI9E08484ad810CHBCompareIS0_EE7indexOfERKS0_=0x08484bb0 _ZN10CHBCompareI9E08484ad8EC1ERKS1_=0x08484b4c _ZNK7CHBListI9E08484ad8EixEi=0x08484990 _ZNK10CHBCompareI9E08484ad8E7compareERKS0_S3_=0x08484abc _Z12hbLowerBoundI9E0881fe7010CHBCompareIS0_EEiPKT_iRS4_RKT0_=0x0881fe70 _ZNK13CHBSortedListI9E0881fe7010CHBCompareIS0_EE4findERKS0_=0x0881fee4 _ZNK13CHBSortedListI9E0881fe7010CHBCompareIS0_EE7indexOfERKS0_=0x0881ff38 _ZN10CHBCompareI9E0881fe70EC1ERKS1_=0x0881fe4c _ZNK7CHBListI9E0881fe70EixEi=0x0881fc6c _ZNK10CHBCompareI9E0881fe70E7compareERKS0_S3_=0x0881fe5c _Z12hbLowerBoundI9E0898ad9010CHBCompareIS0_EEiPKT_iRS4_RKT0_=0x0898ad90 _ZNK13CHBSortedListI9E0898ad9010CHBCompareIS0_EE4findERKS0_=0x0898b1d0 _ZNK13CHBSortedListI9E0898ad9010CHBCompareIS0_EE7indexOfERKS0_=0x0898b224 _ZN10CHBCompareI9E0898ad90EC1ERKS1_=0x0898b1c0 _ZNK7CHBListI9E0898ad90EixEi=0x08989988 _ZNK10CHBCompareI9E0898ad90E7compareERKS0_S3_=0x0898ad74 */
#include "CHBList.h"

template <class T> struct CHBCompare {
    CHBCompare();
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

struct E08f8a09c { int m[2]; };

template <> int CHBCompare<E08f8a09c>::compare(const E08f8a09c &a, const E08f8a09c &b) const;
template <> CHBCompare<E08f8a09c>::CHBCompare(const CHBCompare &compare);
template <> const E08f8a09c &CHBList<E08f8a09c>::operator[](int i) const;

template int CHBSortedList<E08f8a09c, CHBCompare<E08f8a09c> >::find(const E08f8a09c &value) const;
template int CHBSortedList<E08f8a09c, CHBCompare<E08f8a09c> >::indexOf(const E08f8a09c &value) const;
template <> void CHBList<E08f8a09c>::insert(int index, int n, const E08f8a09c *values);
template <> E08f8a09c &CHBList<E08f8a09c>::operator[](int i);
template int CHBSortedList<E08f8a09c, CHBCompare<E08f8a09c> >::insert(const E08f8a09c &value);

struct E08484ad8 { int m[2]; };

template <> int CHBCompare<E08484ad8>::compare(const E08484ad8 &a, const E08484ad8 &b) const;
template <> CHBCompare<E08484ad8>::CHBCompare(const CHBCompare &compare);
template <> const E08484ad8 &CHBList<E08484ad8>::operator[](int i) const;

template int CHBSortedList<E08484ad8, CHBCompare<E08484ad8> >::find(const E08484ad8 &value) const;
template int CHBSortedList<E08484ad8, CHBCompare<E08484ad8> >::indexOf(const E08484ad8 &value) const;
template <> void CHBList<E08484ad8>::insert(int index, int n, const E08484ad8 *values);
template <> E08484ad8 &CHBList<E08484ad8>::operator[](int i);
template int CHBSortedList<E08484ad8, CHBCompare<E08484ad8> >::insert(const E08484ad8 &value);

struct E0881fe70 { int m[2]; };

template <> int CHBCompare<E0881fe70>::compare(const E0881fe70 &a, const E0881fe70 &b) const;
template <> CHBCompare<E0881fe70>::CHBCompare(const CHBCompare &compare);
template <> const E0881fe70 &CHBList<E0881fe70>::operator[](int i) const;

template int CHBSortedList<E0881fe70, CHBCompare<E0881fe70> >::find(const E0881fe70 &value) const;
template int CHBSortedList<E0881fe70, CHBCompare<E0881fe70> >::indexOf(const E0881fe70 &value) const;

struct E0898ad90 { int m[2]; };

template <> int CHBCompare<E0898ad90>::compare(const E0898ad90 &a, const E0898ad90 &b) const;
template <> CHBCompare<E0898ad90>::CHBCompare(const CHBCompare &compare);
template <> const E0898ad90 &CHBList<E0898ad90>::operator[](int i) const;

template int CHBSortedList<E0898ad90, CHBCompare<E0898ad90> >::find(const E0898ad90 &value) const;
template int CHBSortedList<E0898ad90, CHBCompare<E0898ad90> >::indexOf(const E0898ad90 &value) const;
