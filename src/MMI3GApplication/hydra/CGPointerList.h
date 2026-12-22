#ifndef CGPOINTERLIST_H
#define CGPOINTERLIST_H

struct CGPointerListBase {
    CGPointerListBase();
    CGPointerListBase(int capacity);
    ~CGPointerListBase();
    void *&at(int index) __asm__("FUN_0805f3e4");
    void insert(int index, int count, void *const *values) __asm__("FUN_0805f480");
    int indexOf(void *const &value) __asm__("FUN_0807be4c");
    void remove(int first, int last) __asm__("FUN_080772e0");
    void remove(void *const &value) __asm__("FUN_0807bf28");
    void swap(CGPointerListBase &other) __asm__("FUN_0842be74");
    void resize(int count, void *const &fill) __asm__("FUN_080774b0");
    void removeLast() __asm__("FUN_0805f304");

    int m_count;
    int m_capacity;
    void **m_data;
};

template <class T> struct CGPointerList : CGPointerListBase {
    CGPointerList() : m_default(0) {}
    CGPointerList(int capacity) : CGPointerListBase(capacity), m_default(0) {}
    int count() const { return m_count; }
    T *operator[](int index) { return (T *)at(index); }
    void add(T *value)
    {
        void *copy = value;
        insert(m_count, 1, &copy);
    }
    int indexOf(T *value)
    {
        void *copy = value;
        return CGPointerListBase::indexOf(copy);
    }
    void remove(int first, int last) { CGPointerListBase::remove(first, last); }
    void remove(T *value)
    {
        void *copy = value;
        CGPointerListBase::remove(copy);
    }
    void clear()
    {
        void *fill = 0;
        resize(0, fill);
    }

    T *m_default;
};

#endif
