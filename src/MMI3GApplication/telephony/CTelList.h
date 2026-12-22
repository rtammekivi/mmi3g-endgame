#ifndef CTELLIST_H
#define CTELLIST_H

template <class T> class CTelList {
public:
    CTelList();
    CTelList(int capacity);
    CTelList(const CTelList &other);
    ~CTelList();
    int count() const { return m_count; }
    T &operator[](int i) { return const_cast<T &>(static_cast<const CTelList &>(*this)[i]); }
    const T &operator[](int i) const;
    void append(const T &value);
    void remove(int from, int to);
    void removeAt(int i) { remove(i, i); }
    void removeElement(const T &value);
    void insert(int at, int n, const T &value);
    void removeAll();
    int indexOf(const T &value) const;
    CTelList &operator=(const CTelList &other);
    bool operator==(const CTelList &other) const;
    void resize(int n, const T &fill);

private:
    int m_count;
    int m_capacity;
    T *m_data;
    T m_default;
};

#endif
