/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/dev-mv2trace/hb */
/* asmtree-syms: _ZNK10CHBCompareI9E080446f8E7compareERKS0_S3_=0x080446f8 _ZN10CHBCompareI9E080446f8EC1ERKS1_=0x08044788 _ZNK7CHBListI9E080446f8EixEi=0x0804455c _ZN7CHBListI9E080446f8EixEi=0x08044630 _ZN7CHBListI9E080446f8E6insertEiiPKS0_=0x08044a20 _Z12hbLowerBoundI9E080446f810CHBCompareIS0_EEiPKT_iRS4_RKT0_=0x08044714 _ZNK13CHBSortedListI9E080446f810CHBCompareIS0_EE4findERKS0_=0x08044798 _ZNK13CHBSortedListI9E080446f810CHBCompareIS0_EE7indexOfERKS0_=0x080447ec _ZN13CHBSortedListI9E080446f810CHBCompareIS0_EE6insertERKS0_=0x08044b64 _ZN9E080446f8C1ERKiS1_=0x08044336 _ZN9E080446f8D1Ev=0x0804434c _ZNK6CHBMapI9E080446f810CHBCompareIS0_EiE10indexOfKeyERKi=0x08044844 _ZN6CHBMapI9E080446f810CHBCompareIS0_EiE6insertERKiS5_=0x08044bd8 _ZNK10CHBCompareI9E08044668E7compareERKS0_S3_=0x08044668 _ZN10CHBCompareI9E08044668EC1ERKS1_=0x08044888 _ZNK7CHBListI9E08044668EixEi=0x080445a8 _ZN7CHBListI9E08044668EixEi=0x080445f8 _ZN7CHBListI9E08044668E6insertEiiPKS0_=0x08044d9c _Z12hbLowerBoundI9E0804466810CHBCompareIS0_EEiPKT_iRS4_RKT0_=0x08044684 _ZNK13CHBSortedListI9E0804466810CHBCompareIS0_EE4findERKS0_=0x08044898 _ZNK13CHBSortedListI9E0804466810CHBCompareIS0_EE7indexOfERKS0_=0x080448ec _ZN13CHBSortedListI9E0804466810CHBCompareIS0_EE6insertERKS0_=0x08044ee0 _ZN9E08044668C1ERKiRK9V08044668=0x080442d4 _ZN9E08044668D1Ev=0x080442f4 _ZN6CHBMapI9E0804466810CHBCompareIS0_E9V08044668E6insertERKiRKS3_=0x08044f54 _ZNK10CHBCompareI9E0804b87cE7compareERKS0_S3_=0x0804b87c _ZN10CHBCompareI9E0804b87cEC1ERKS1_=0x0804b90c _ZNK7CHBListI9E0804b87cEixEi=0x0804b590 _Z12hbLowerBoundI9E0804b87c10CHBCompareIS0_EEiPKT_iRS4_RKT0_=0x0804b898 _ZNK13CHBSortedListI9E0804b87c10CHBCompareIS0_EE4findERKS0_=0x0804b91c _ZNK13CHBSortedListI9E0804b87c10CHBCompareIS0_EE7indexOfERKS0_=0x0804b970 _ZN9E0804b87cC1ERKiS1_=0x0804b464 _ZN9E0804b87cD1Ev=0x0804b47a _ZNK6CHBMapI9E0804b87c10CHBCompareIS0_EiE10indexOfKeyERKi=0x0804b9c8 _ZNK7CHBListIiEixEi=0x08048104 _ZN7CHBListIiEixEi=0x08047cc8 _ZN7CHBListIiE6insertEiiPKi=0x08048644 _Z12hbLowerBoundIi11CHBCompareNIiEEiPKT_iRS3_RKT0_=0x080480b8 _ZNK13CHBSortedListIi11CHBCompareNIiEE4findERKi=0x080483ec _ZNK13CHBSortedListIi11CHBCompareNIiEE7indexOfERKi=0x0804842c _ZN13CHBSortedListIi11CHBCompareNIiEE6insertERKi=0x08048728 _ZN9V08044668C1Ev=0x08044280 _ZN9V08044668D1Ev=0x08044296 _ZNK6CHBMapI9E0804466810CHBCompareIS0_E9V08044668E10indexOfKeyERKi=0x08044944 */
#include "CHBList.h"

template <class T> struct CHBCompare {
    CHBCompare();
    CHBCompare(const CHBCompare &compare);
    int compare(const T &a, const T &b) const;
};

template <class T> struct CHBCompareN {
    int compare(const T &a, const T &b) const
    {
        if (a > b)
            return -1;
        return b > a;
    }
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
    CHBSortedList();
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

template <class T, class C, class V> class CHBMap : public CHBSortedList<T, C> {
public:
    int indexOfKey(const int &key) const;
    int insert(const int &key, const V &value);
};

template <class T, class C, class V> int CHBMap<T, C, V>::indexOfKey(const int &key) const
{
    return this->indexOf(T(key, V()));
}

template <class T, class C, class V> int CHBMap<T, C, V>::insert(const int &key, const V &value)
{
    return CHBSortedList<T, C>::insert(T(key, value));
}

struct E080446f8 {
    E080446f8(const int &a, const int &b);
    ~E080446f8();
    char m_d[8];
};

template <> int CHBCompare<E080446f8>::compare(const E080446f8 &a, const E080446f8 &b) const;
template <> CHBCompare<E080446f8>::CHBCompare(const CHBCompare &compare);
template <> const E080446f8 &CHBList<E080446f8>::operator[](int i) const;
template <> E080446f8 &CHBList<E080446f8>::operator[](int i);
template <> void CHBList<E080446f8>::insert(int index, int n, const E080446f8 *values);
template int hbLowerBound<E080446f8, CHBCompare<E080446f8> >(const E080446f8 *first, int n, const E080446f8 &value, const CHBCompare<E080446f8> &compare);
template int CHBSortedList<E080446f8, CHBCompare<E080446f8> >::find(const E080446f8 &value) const;
template int CHBSortedList<E080446f8, CHBCompare<E080446f8> >::indexOf(const E080446f8 &value) const;
template int CHBSortedList<E080446f8, CHBCompare<E080446f8> >::insert(const E080446f8 &value);
template int CHBMap<E080446f8, CHBCompare<E080446f8>, int>::indexOfKey(const int &key) const;
template int CHBMap<E080446f8, CHBCompare<E080446f8>, int>::insert(const int &key, const int &value);

struct V08044668 {
    int m[3];
    V08044668();
    ~V08044668();
};

struct E08044668 {
    E08044668(const int &a, const V08044668 &b);
    ~E08044668();
    char m_d[16];
};

template <> int CHBCompare<E08044668>::compare(const E08044668 &a, const E08044668 &b) const;
template <> CHBCompare<E08044668>::CHBCompare(const CHBCompare &compare);
template <> const E08044668 &CHBList<E08044668>::operator[](int i) const;
template <> E08044668 &CHBList<E08044668>::operator[](int i);
template <> void CHBList<E08044668>::insert(int index, int n, const E08044668 *values);
template int hbLowerBound<E08044668, CHBCompare<E08044668> >(const E08044668 *first, int n, const E08044668 &value, const CHBCompare<E08044668> &compare);
template int CHBSortedList<E08044668, CHBCompare<E08044668> >::find(const E08044668 &value) const;
template int CHBSortedList<E08044668, CHBCompare<E08044668> >::indexOf(const E08044668 &value) const;
template int CHBSortedList<E08044668, CHBCompare<E08044668> >::insert(const E08044668 &value);
template int CHBMap<E08044668, CHBCompare<E08044668>, V08044668>::indexOfKey(const int &key) const;
template int CHBMap<E08044668, CHBCompare<E08044668>, V08044668>::insert(const int &key, const V08044668 &value);

struct E0804b87c {
    E0804b87c(const int &a, const int &b);
    ~E0804b87c();
    char m_d[8];
};

template <> int CHBCompare<E0804b87c>::compare(const E0804b87c &a, const E0804b87c &b) const;
template <> CHBCompare<E0804b87c>::CHBCompare(const CHBCompare &compare);
template <> const E0804b87c &CHBList<E0804b87c>::operator[](int i) const;
template int hbLowerBound<E0804b87c, CHBCompare<E0804b87c> >(const E0804b87c *first, int n, const E0804b87c &value, const CHBCompare<E0804b87c> &compare);
template int CHBSortedList<E0804b87c, CHBCompare<E0804b87c> >::find(const E0804b87c &value) const;
template int CHBSortedList<E0804b87c, CHBCompare<E0804b87c> >::indexOf(const E0804b87c &value) const;
template int CHBMap<E0804b87c, CHBCompare<E0804b87c>, int>::indexOfKey(const int &key) const;

template <> const int &CHBList<int>::operator[](int i) const;
template <> int &CHBList<int>::operator[](int i);
template <> void CHBList<int>::insert(int index, int n, const int *values);
template int hbLowerBound<int, CHBCompareN<int> >(const int *first, int n, const int &value, const CHBCompareN<int> &compare);
template int CHBSortedList<int, CHBCompareN<int> >::find(const int &value) const;
template int CHBSortedList<int, CHBCompareN<int> >::indexOf(const int &value) const;
template int CHBSortedList<int, CHBCompareN<int> >::insert(const int &value);
