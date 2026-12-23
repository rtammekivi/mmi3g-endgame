#ifndef THBVECTOR_H
#define THBVECTOR_H

#include <stdlib.h>
#include <string.h>

inline void *operator new(size_t, void *place)
{
    return place;
}

class THBVectorBase {
public:
    THBVectorBase(int capacity);

    int checkInsert(int index, const void *element, int line) const;
    int checkRemove(int from, int to, int line) const;
    int checkPut(int size, int line) const;
    int checkGet(int index, int line) const;
    int calculateCapacity(int size) const;
    static void exchange(THBVectorBase &a, THBVectorBase &b);

protected:
    THBVectorBase() : m_size(0), m_capacity(0) {}

    int m_size;
    int m_capacity;
};

template <class T> class THBCompare {
public:
    THBCompare() {}
    THBCompare(const THBCompare &) {}

    int compare(const T &a, const T &b) const;
};

template <class T> int THBCompare<T>::compare(const T &a, const T &b) const
{
    if (a < b)
        return -1;
    return b < a ? 1 : 0;
}

template <class T> class THBVector : public THBVectorBase {
public:
    THBVector();
    ~THBVector();

    T &operator[](int index);
    void sort(int from, int to, THBCompare<T> compare);
    void resize(int size, const T &value);
    void clear();
    void insert(int index, int count, const T *elements);
    void append(const T &element);

private:
    static void destroy(T *p, int n);
    static void construct(T *p, const T &value, int n);
    static void move(T *to, const T *from, int n);
    static void copy(T *to, const T *from, int n);
    static void assign(T *to, const T *from, int n);
    int compareElements(int a, int b, const THBCompare<T> &compare)
    {
        const T &second = (*this)[b];

        return compare.compare((*this)[a], second);
    }
    void reserve(int capacity);
    void put(int index, const T *elements, int count);

    T *m_elements;
};

template <class T> THBVector<T>::THBVector() : m_elements(0)
{
}

template <class T> THBVector<T>::~THBVector()
{
    destroy(m_elements, m_size);
    free(m_elements);
    m_elements = 0;
}

template <class T> T &THBVector<T>::operator[](int index)
{
    if (checkGet(index, 853))
        return m_elements[index];
    return *(T *)0;
}

template <class T> void THBVector<T>::append(const T &element)
{
    insert(m_size, 1, &element);
}

template <class T> void THBVector<T>::destroy(T *p, int n)
{
    while (n-- != 0) {
        p->~T();
        p++;
    }
}

template <class T> void THBVector<T>::construct(T *p, const T &value, int n)
{
    while (n-- != 0)
        new (p++) T(value);
}

template <class T> void THBVector<T>::assign(T *to, const T *from, int n)
{
    copy(to, from, n);
}

template <class T> void THBVector<T>::sort(int from, int to, THBCompare<T> compare)
{
    if (from == to)
        return;

    int lo;
    int hi;
    int middle;

    if (from < to) {
        lo = from;
        hi = to;
        middle = (from + to) >> 1;
        do {
            while (lo != middle && compareElements(lo, middle, compare) < 0)
                lo++;
            while (hi != middle && compareElements(hi, middle, compare) > 0)
                hi--;
            if (lo < hi) {
                if (compareElements(lo, hi, compare) != 0) {
                    T tmp = (*this)[hi];
                    (*this)[hi] = (*this)[lo];
                    (*this)[lo] = tmp;
                    if (middle == lo)
                        middle = hi;
                    else if (middle == hi)
                        middle = lo;
                }
                lo++;
                hi--;
            }
        } while (lo < hi);
        if (lo == hi) {
            if (lo != middle && compareElements(lo, middle, compare) > 0)
                hi = lo - 1;
            else
                lo++;
        }
        if (hi > from)
            sort(from, hi, compare);
        if (to > lo)
            sort(lo, to, compare);
    } else {
        lo = to;
        hi = from;
        middle = (from + to) >> 1;
        do {
            while (lo != middle && compareElements(lo, middle, compare) > 0)
                lo++;
            while (hi != middle && compareElements(hi, middle, compare) < 0)
                hi--;
            if (lo < hi) {
                if (compareElements(lo, hi, compare) != 0) {
                    T tmp = (*this)[hi];
                    (*this)[hi] = (*this)[lo];
                    (*this)[lo] = tmp;
                    if (middle == lo)
                        middle = hi;
                    else if (middle == hi)
                        middle = lo;
                }
                lo++;
                hi--;
            }
        } while (lo < hi);
        if (lo == hi) {
            if (lo != middle && compareElements(lo, middle, compare) < 0)
                hi = lo - 1;
            else
                lo++;
        }
        if (hi > to)
            sort(hi, to, compare);
        if (from > lo)
            sort(from, lo, compare);
    }
}

template <class T> void THBVector<T>::move(T *to, const T *from, int n)
{
    if (to < from) {
        while (n-- != 0) {
            T tmp(*from++);
            new (to++) T(tmp);
        }
    } else if (to > from) {
        to += n;
        from += n;
        while (n-- != 0) {
            T tmp(*--from);
            new (--to) T(tmp);
        }
    }
}

template <class T> void THBVector<T>::reserve(int capacity)
{
    if (m_capacity < capacity) {
        T *old = m_elements;
        T *elements = (T *)malloc(capacity * sizeof(T));

        if (m_size > 0 && m_elements != 0)
            move(elements, m_elements, m_size);
        m_elements = elements;
        m_capacity = capacity;
        destroy(old, m_size);
        free(old);
    }
}

template <class T> void THBVector<T>::resize(int size, const T &value)
{
    if (checkPut(size, 816)) {
        if (m_size < size) {
            if (m_capacity < size)
                reserve(calculateCapacity(size));
            construct(m_elements + m_size, value, size - m_size);
            m_size = size;
        } else {
            if (m_size > size)
                destroy(m_elements + size, m_size - size);
            m_size = size;
        }
    }
}

template <class T> void THBVector<T>::clear()
{
    T value;

    memset(&value, 0, sizeof(value));
    resize(0, value);
}

template <class T> void THBVector<T>::copy(T *to, const T *from, int n)
{
    if (to < from) {
        while (n-- != 0)
            *to++ = *from++;
    } else if (to > from) {
        to += n;
        from += n;
        while (n-- != 0)
            *--to = *--from;
    }
}

template <class T> void THBVector<T>::put(int index, const T *elements, int count)
{
    int assigned = count;
    int constructed;

    if (index >= m_size) {
        constructed = count;
        assigned = 0;
    } else if (index + count >= m_size) {
        constructed = index + count - m_size;
        assigned -= constructed;
    } else {
        constructed = 0;
    }
    if (constructed > 0)
        move(m_elements + assigned + index, elements + assigned, constructed);
    if (assigned > 0)
        assign(m_elements + index, elements, assigned);
}

template <class T> void THBVector<T>::insert(int index, int count, const T *elements)
{
    if (checkInsert(index, elements, 736)) {
        int size = m_size + count;

        if (m_capacity < size)
            reserve(calculateCapacity(size));
        if (index < m_size)
            put(index + count, m_elements + index, m_size - index);
        put(index, elements, count);
        m_size = size;
    }
}

#endif
