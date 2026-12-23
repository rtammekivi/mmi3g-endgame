#ifndef CGMAPNAMEMANAGERLISTS_H
#define CGMAPNAMEMANAGERLISTS_H

#pragma interface
#include "CHBSortedList.h"

struct SGMapNameElement {
    int operator>(const SGMapNameElement &other) const __asm__("FUN_0927e108");
    SGMapNameElement() : m_tile(0), m_8(0), m_12(0) {}

    unsigned long long m_tile;
    int m_8;
    int m_12;
};

struct CGMapNameElementCompare : CHBCompareKeys<SGMapNameElement> {
    CGMapNameElementCompare() {}
    CGMapNameElementCompare(const CGMapNameElementCompare &) {}
    ~CGMapNameElementCompare() {}
};

#endif
