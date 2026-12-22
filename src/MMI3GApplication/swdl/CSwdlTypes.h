#ifndef CSWDLTYPES_H
#define CSWDLTYPES_H

#include "CHBString.h"

template <class T> struct CSwdlList {
    int m_count;
    int m_capacity;
    T *m_data;
    T m_default;

    int count() const { return m_count; }
    const T &operator[](int i) const;
};

template <> const CHBString &CSwdlList<CHBString>::operator[](int i) const __asm__("FUN_0806c590");
template <> const int &CSwdlList<int>::operator[](int i) const __asm__("FUN_080d3950");
template <> const unsigned char &CSwdlList<unsigned char>::operator[](int i) const __asm__("FUN_08085ec0");

typedef CSwdlList<CHBString> CSwdlStringList;
typedef CSwdlList<int> CSwdlIntList;
typedef CSwdlList<unsigned char> CSwdlByteList;

#endif
