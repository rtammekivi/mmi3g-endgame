#ifndef CHBSTRINGLIST_H
#define CHBSTRINGLIST_H

#pragma interface

#include "CHBString.h"

class CHBStringList {
public:
    CHBStringList();
    CHBStringList(const CHBStringList &other);
    ~CHBStringList();
    CHBStringList &operator=(const CHBStringList &other) __asm__("FUN_080b1208");
    CHBString &operator[](int index) __asm__("FUN_080643b4");
    const CHBString &operator[](int index) const __asm__("FUN_0806c590");
    int indexOf(const CHBString &value) const __asm__("FUN_080af8b8");
    void insert(int index, int count, const CHBString *values) __asm__("FUN_08064c00");
    void remove(int first, int last) __asm__("FUN_080b4860");
    void resize(int count, const CHBString &fill) __asm__("FUN_0806e14c");
    void clear() { resize(0, CHBString()); }
    void append(const CHBString &value) { insert(count(), 1, &value); }
    int count() const { return m_count; }

    int m_count;
    int m_capacity;
    CHBString *m_data;
    CHBString m_default;
};

#endif
