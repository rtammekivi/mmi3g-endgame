#ifndef CTELLIST_H
#define CTELLIST_H

template <class T> class CTelList {
public:
    CTelList();
    CTelList(int capacity);
    CTelList(const CTelList &other);
    ~CTelList();
    int count() const { return m_count; }
    T &operator[](int i);
    const T &operator[](int i) const;
    void append(const T &value);
    void resize(int n, const T &fill);

private:
    int m_count;
    int m_capacity;
    T *m_data;
    T m_default;
};

#endif
