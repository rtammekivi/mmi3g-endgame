#ifndef CDTCENVIRONMENT_H
#define CDTCENVIRONMENT_H

#include "CHBString.h"

#pragma interface

template <class T> class CHBList {
public:
    CHBList();
    ~CHBList();
    void append(const T &item);
    int find(const T &item) const;
    T &operator[](int index);
    const T &operator[](int index) const;
    void resize(int count, const T &item = T());
    int count() const { return m_count; }

private:
    int m_count;
    int m_capacity;
    T *m_items;
    T m_default;
};

class CDtcEnvironment {
public:
    CDtcEnvironment();
    CDtcEnvironment(int capacity);
    ~CDtcEnvironment();
    int assign(const unsigned char *data, unsigned char size, int offset) __asm__("FUN_08c7ab14");

private:
    void *m_data;
};

#endif
