#ifndef CNAVSTRINGLIST_H
#define CNAVSTRINGLIST_H

#include "CHBString.h"

class CNavStringList {
public:
    CNavStringList();
    CNavStringList(const CNavStringList &other);
    ~CNavStringList();

    CNavStringList &operator=(const CNavStringList &other) __asm__("FUN_080b1208");

    bool operator==(const CNavStringList &other) const __asm__("FUN_081d7d04");
    CHBString &at(int index) __asm__("FUN_080643b4");
    const CHBString &at(int index) const __asm__("FUN_0806c590");
    void resize(int count, const CHBString &text) __asm__("FUN_0806e14c");
    void reserve(int count) __asm__("FUN_0806c5c4");
    void append(const CHBString &text) __asm__("FUN_08064d54");
    void remove(int first, int last) __asm__("FUN_080b4860");
    void clear() __asm__("FUN_0806e1c4");
    int count() const { return m_count; }

private:
    int m_count;
    int m_4[3];
};

#endif
