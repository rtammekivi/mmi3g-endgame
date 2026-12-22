#ifndef CSWSTRINGLIST_H
#define CSWSTRINGLIST_H

#pragma interface

#include "CHBString.h"

class CSWStringList {
public:
    CSWStringList();
    ~CSWStringList();
    int count() const { return m_count; }
    const CHBString &at(int index) const __asm__("FUN_0806c590");
    const CHBString &entry(int index) const __asm__("FUN_080643b4");
    int find(const CHBString &text) const __asm__("FUN_080af8b8");
    void removeAll() __asm__("FUN_0806e1c4");
    void append(const CHBString &text) __asm__("FUN_08064d54");

private:
    int m_count;
    int m_capacity;
    CHBString *m_data;
    CHBString m_default;
};

#endif
