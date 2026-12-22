#ifndef CSWDLSORTEDSTRINGS_H
#define CSWDLSORTEDSTRINGS_H

#pragma interface

#include "CSwdlString.h"

class CSwdlSortedStrings {
public:
    typedef int (*Compare)(const CSwdlString &a, const CSwdlString &b);

    CSwdlSortedStrings(int capacity);
    ~CSwdlSortedStrings();
    int count() const { return m_count; }
    CSwdlString &operator[](int i) __asm__("FUN_0860fb5c");
    void append(const CSwdlString &value) __asm__("FUN_08615ff4");
    void sort(int from, int to, Compare compare) __asm__("FUN_0863cfd0");
    void clear() __asm__("FUN_08622aa0");

private:
    int m_count;
    int m_capacity;
    CSwdlString *m_data;
    CSwdlString m_default;
};

#endif
