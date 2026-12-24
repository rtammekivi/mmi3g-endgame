#ifndef CHBSORTEDLIST_H
#define CHBSORTEDLIST_H

#include "CHBList.h"

template <class T, class C> int hbListLowerBound(const T *values, int count, const T &value, C compare)
{
    int first = 0;
    while (count > 0) {
        int half = count / 2;
        int rest = half;
        if (compare(values[first + half], value) > 0) {
            rest++;
            count -= rest;
            first += rest;
            rest = count;
        }
        count = rest;
    }
    return first;
}

template <class T, class C> struct CHBSortedList : CHBList<T> {
#ifdef CHBLIST_CTOR_OUT_OF_LINE
    CHBSortedList(int allowsDuplicates = 0);
#else
    CHBSortedList(int allowsDuplicates = 0) : m_allowsDuplicates(allowsDuplicates) {}
#endif
    CHBSortedList(int allowsDuplicates, int capacity);
    CHBSortedList(const CHBSortedList &other);
    ~CHBSortedList();
    CHBSortedList &operator=(const CHBSortedList &other)
    {
        if (this != &other) {
            CHBList<T>::operator=(other);
            m_allowsDuplicates = other.m_allowsDuplicates;
        }
        return *this;
    }

    void removeAll() { this->resize(0, T()); }
    const T &at(int index) const { return CHBList<T>::operator[](index); }

    int m_allowsDuplicates;
    C m_compare;

    int find(const T &value) const;
    int insertSorted(const T &value);
};

template <class T, class C>
CHBSortedList<T, C>::CHBSortedList(const CHBSortedList &other)
    : CHBList<T>(other), m_allowsDuplicates(other.m_allowsDuplicates)
{
}

template <class T, class C>
CHBSortedList<T, C>::CHBSortedList(int allowsDuplicates, int capacity)
    : CHBList<T>(capacity), m_allowsDuplicates(allowsDuplicates)
{
}

template <class T, class C> CHBSortedList<T, C>::~CHBSortedList()
{
}

template <class T, class C> int CHBSortedList<T, C>::find(const T &value) const
{
    int count = this->m_count;
    int index = hbListLowerBound(count > 0 ? &(*this)[0] : 0, count, value, m_compare);
    if (index >= this->m_count || m_compare((*this)[index], value) != 0)
        index = -1;
    return index;
}

template <class T, class C> int CHBSortedList<T, C>::insertSorted(const T &value)
{
    int isInserted = 0;
    const CHBSortedList *list = this;
    int count = this->m_count;
    int index = hbListLowerBound(count > 0 ? &(*list)[0] : 0, count, value, m_compare);
    if (m_allowsDuplicates || index >= this->m_count || m_compare((*this)[index], value) != 0) {
        insert(index, 1, &value);
        isInserted = 1;
    }
    return isInserted;
}

template <class K, class V> struct CHBMapEntry {
    CHBMapEntry();
    ~CHBMapEntry();
    CHBMapEntry(const K &key, const V &value);
    CHBMapEntry &operator=(const CHBMapEntry &other)
    {
        if (this != &other) {
            m_key = other.m_key;
            m_value = other.m_value;
        }
        return *this;
    }

    const K &key() const { return m_key; }
    const V &value() const { return m_value; }

    K m_key;
    V m_value;
};

template <class K, class V> CHBMapEntry<K, V>::CHBMapEntry() : m_key(), m_value()
{
}

template <class K, class V> CHBMapEntry<K, V>::~CHBMapEntry()
{
}

template <class K, class V> CHBMapEntry<K, V>::CHBMapEntry(const K &key, const V &value) : m_key(key), m_value(value)
{
}

template <class K, class V> inline CHBMapEntry<K, V> hbMapEntry(const K &key, const V &value)
{
    return CHBMapEntry<K, V>(key, value);
}

template <class E, class C> struct CHBCompareEntries : private C {
    int operator()(const E &a, const E &b) const { return C::operator()(a.m_key, b.m_key); }
};

template <class K> struct CHBCompareKeys {
    int operator()(const K &a, const K &b) const
    {
        if (a > b)
            return -1;
        if (b > a)
            return 1;
        return 0;
    }
};

#endif
