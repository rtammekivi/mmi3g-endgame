#ifndef CASWDLLOGLIST_H
#define CASWDLLOGLIST_H

template <class T> class CSWLogPtr {
public:
    CSWLogPtr(T *object);
    ~CSWLogPtr();
    T *operator->() const;
    T &operator*() const;

private:
    T *m_object;
};

template <class T> class CSWLogList {
public:
    CSWLogList(int size, int grow);
    ~CSWLogList();
    int count() const;
    const CSWLogPtr<T> &at(int index) const;
    void append(const CSWLogPtr<T> &object);
    void removeAll();
    void shrink();

private:
    void *m_vtable;
    int m_count;
    int m_capacity;
    T **m_data;
    int m_16;
};

#endif
