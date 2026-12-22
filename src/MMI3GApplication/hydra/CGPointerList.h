#ifndef CGPOINTERLIST_H
#define CGPOINTERLIST_H

struct CGPointerListBase {
    CGPointerListBase();
    ~CGPointerListBase();
    void *&at(int index) __asm__("FUN_0805f3e4");
    void insert(int index, int count, void *const *values) __asm__("FUN_0805f480");
    void append(void *const &value) __asm__("FUN_0807bf28");
    void removeLast() __asm__("FUN_0805f304");

    int m_count;
    int m_capacity;
    void **m_data;
};

template <class T> struct CGPointerList : CGPointerListBase {
    CGPointerList() : m_default(0) {}
    int count() const { return m_count; }
    T *operator[](int index) { return (T *)at(index); }
    void add(T *value)
    {
        void *copy = value;
        insert(m_count, 1, &copy);
    }
    void append(T *value)
    {
        void *copy = value;
        CGPointerListBase::append(copy);
    }

    T *m_default;
};

#endif
