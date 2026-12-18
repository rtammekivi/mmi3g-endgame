#ifndef CHBSORTEDLIST_H
#define CHBSORTEDLIST_H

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
    CHBSortedList(int multi);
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

#endif
