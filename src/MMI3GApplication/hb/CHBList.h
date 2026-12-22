#ifndef CHBLIST_H
#define CHBLIST_H

int hbListCheckIndex(const void *list, int index, int line) __asm__("FUN_080849dc");
int hbListCheckInsert(const void *list, int index, const void *values, int line) __asm__("FUN_080848b8");
int hbListGrow(const void *list, int count) __asm__("FUN_08084a3c");
int hbListCheckResize(const void *list, int count, int line) __asm__("FUN_080849a4");
void hbListSwap(void *a, void *b) __asm__("FUN_08084a60");
int hbListCheckRemove(const void *list, int first, int last, int line) __asm__("FUN_08084924");
void hbListInit(void *list, int capacity) __asm__("FUN_0808489c");

#ifdef CHBLIST_CTOR_OUT_OF_LINE
struct CHBListBase {
    ~CHBListBase() {}
};

template <class T> struct CHBList : CHBListBase {
#else
template <class T> struct CHBList {
#endif
    int m_count;
    int m_capacity;
    T *m_data;
    T m_default;

#ifdef CHBLIST_CTOR_OUT_OF_LINE
    CHBList();
#else
    CHBList() : m_count(0), m_capacity(0), m_data(0) {}
#endif
    CHBList(int capacity);
    CHBList(const CHBList &other);
    ~CHBList();
    CHBList &operator=(const CHBList &other);
    void swap(CHBList &other);
    static T *allocate(int n) { return n ? new T[n] : 0; }
    int count() const { return m_count; }
    T &operator[](int i);
    const T &operator[](int i) const;
    void append(const T &value);
    void insert(int index, int n, const T *values);
    void resize(int n, const T &fill);
    void reserve(int n);
    void squeeze();
    void clear();
    void remove(int first, int last);
};

#ifdef CHBLIST_CTOR_OUT_OF_LINE
template <class T> CHBList<T>::CHBList() : m_count(0), m_capacity(0), m_data(0)
{
}
#endif

template <class T> CHBList<T>::CHBList(int capacity)
{
    hbListInit(this, capacity);
    m_data = new T[m_capacity];
    m_default = T();
}

template <class T> T &CHBList<T>::operator[](int i)
{
    if (hbListCheckIndex(this, i, 851))
        return m_data[i];
    return m_default;
}

template <class T> const T &CHBList<T>::operator[](int i) const
{
    if (hbListCheckIndex(this, i, 872))
        return m_data[i];
    return m_default;
}

template <class T> void hbListCopy(T *dst, const T *src, int n);

template <class T>
CHBList<T>::CHBList(const CHBList &other)
    : m_count(other.m_count), m_capacity(other.m_capacity), m_data(allocate(other.m_capacity)),
      m_default(other.m_default)
{
    if (m_count)
        hbListCopy(m_data, other.m_data, m_count);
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

template <class T> void CHBList<T>::squeeze()
{
    if (m_count < m_capacity) {
        T *old = m_data;
        T *data = 0;
        if (m_count > 0) {
            data = new T[m_count];
            hbListCopy(data, m_data, m_count);
        }
        m_data = data;
        m_capacity = m_count;
        if (old)
            delete[] old;
    }
}

template <class T> void CHBList<T>::resize(int n, const T &fill)
{
    if (!hbListCheckResize(this, n, 816))
        return;
    if (m_count < n) {
        if (m_capacity < n)
            reserve(hbListGrow(this, n));
        for (int i = m_count; i < n; i++)
            m_data[i] = fill;
    }
    m_count = n;
}

template <class T> void CHBList<T>::clear()
{
    resize(0, T());
}


template <class T> void CHBList<T>::insert(int index, int n, const T *values)
{
    if (!hbListCheckInsert(this, index, values, 716))
        return;
    int total = m_count + n;
    T *old = 0;
    if (m_capacity < total) {
        old = m_data;
        int capacity = hbListGrow(this, total);
        T *data = new T[capacity];
        if (m_count > 0) {
            hbListCopy(data, m_data, index);
            hbListCopy(data + index + n, m_data + index, count() - index);
        }
        m_data = data;
        m_capacity = capacity;
    } else {
        int i = m_count;
        while (i-- > index)
            m_data[i + n] = m_data[i];
    }
    hbListCopy(m_data + index, values, n);
    m_count = total;
    if (old)
        delete[] old;
}

template <class T> void CHBList<T>::remove(int first, int last)
{
    if (!hbListCheckRemove(this, first, last, 779))
        return;
    int i = last + 1;
    int j = first;
    while (i < m_count)
        m_data[j++] = m_data[i++];
    m_count = count() - (last - first + 1);
}

#endif
