#ifndef CHBLIST_H
#define CHBLIST_H

void hbListInit(void *list, int capacity) __asm__("FUN_0804540c");
int hbListCheckInsert(const void *list, int index, const void *values, int line) __asm__("FUN_08045428");
int hbListCheckRemove(const void *list, int first, int last, int line) __asm__("FUN_08045450");
int hbListCheckResize(const void *list, int count, int line) __asm__("FUN_08045476");
int hbListCheckIndex(const void *list, int index, int line) __asm__("FUN_0804548a");
int hbListGrow(const void *list, int count) __asm__("FUN_080454a6");
void hbListSwap(void *a, void *b) __asm__("FUN_080454ca");

void *operator new[](unsigned int size) throw();

template <class T> void hbListCopy(T *dst, const T *src, int n);

template <class T> struct CHBList {
    int m_count;
    int m_capacity;
    T *m_data;
    T m_default;

    CHBList(int capacity);
    CHBList(const CHBList &o);
    ~CHBList();
    void swap(CHBList &other);
    CHBList &operator=(const CHBList &o);
    void resize(int n, const T &fill);
    void reserve(int n);
    int count() const { return m_count; }
    T &operator[](int i);
    const T &operator[](int i) const;
    void insert(int index, int n, const T *values);
    void remove(int first, int last);
    int indexOf(const T &value) const;
};

template <class T> int CHBList<T>::indexOf(const T &value) const
{
    int i = -1;
    if (m_count > 0) {
        i = m_count;
        for (;;) {
            if (--i == -1)
                break;
            if (value == m_data[i])
                break;
        }
    }
    return i;
}

template <class T> void CHBList<T>::insert(int index, int n, const T *values)
{
    if (!hbListCheckInsert(this, index, values, 699))
        return;
    int total = m_count + n;
    if (m_capacity < total) {
        int capacity = hbListGrow(this, total);
        T *data = new T[capacity];
        if (m_count > 0) {
            hbListCopy(data, m_data, index);
            hbListCopy(data + index + n, m_data + index, count() - index);
        }
        if (m_data)
            delete[] m_data;
        m_data = data;
        m_capacity = capacity;
    } else {
        int i = m_count;
        while (i-- > index)
            m_data[i + n] = m_data[i];
    }
    hbListCopy(m_data + index, values, n);
    m_count = total;
}

template <class T> CHBList<T>::CHBList(int capacity)
{
    hbListInit(this, capacity);
    m_data = new T[m_capacity];
    m_default = T();
}

template <class T> void CHBList<T>::swap(CHBList &other)
{
    hbListSwap(this, &other);
    T *data = m_data;
    m_data = other.m_data;
    other.m_data = data;
}

template <class T> CHBList<T> &CHBList<T>::operator=(const CHBList &o)
{
    if (this != &o) {
        CHBList tmp(o);
        swap(tmp);
    }
    return *this;
}

template <class T> CHBList<T>::~CHBList()
{
    if (m_data)
        delete[] m_data;
    m_data = 0;
}

template <class T> void CHBList<T>::reserve(int n)
{
    if (m_capacity < n) {
        T *old = m_data;
        T *data = new T[n];
        if (m_count > 0 && m_data != 0)
            hbListCopy(data, m_data, m_count);
        m_data = data;
        m_capacity = n;
        if (old)
            delete[] old;
    }
}

template <class T> void CHBList<T>::resize(int n, const T &fill)
{
    if (!hbListCheckResize(this, n, 794))
        return;
    if (m_count < n) {
        if (m_capacity < n)
            reserve(hbListGrow(this, n));
        for (int i = m_count; i < n; i++)
            m_data[i] = fill;
    }
    m_count = n;
}

template <class T> void CHBList<T>::remove(int first, int last)
{
    if (!hbListCheckRemove(this, first, last, 757))
        return;
    for (int i = last + 1, j = first; i < m_count;)
        m_data[j++] = m_data[i++];
    m_count += first - last - 1;
}

template <class T> T &CHBList<T>::operator[](int i)
{
    if (hbListCheckIndex(this, i, 829))
        return m_data[i];
    return m_default;
}

template <class T> const T &CHBList<T>::operator[](int i) const
{
    if (hbListCheckIndex(this, i, 850))
        return m_data[i];
    return m_default;
}

#endif
