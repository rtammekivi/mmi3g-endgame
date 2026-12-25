#ifndef CGMAPNAMEMANAGERLISTS_H
#define CGMAPNAMEMANAGERLISTS_H

#pragma interface
#include "CHBSortedList.h"

struct SGMapNameElement {
    int operator>(const SGMapNameElement &other) const __asm__("FUN_0927e108");
    SGMapNameElement() : m_tile(0), m_level(0), m_element(0) {}
    SGMapNameElement(unsigned long long tile, int level, int element) : m_tile(tile), m_level(level), m_element(element) {}

    unsigned long long m_tile;
    int m_level;
    int m_element;
};

struct CGMapNameElementCompare {
    CGMapNameElementCompare() {}
    CGMapNameElementCompare(const CGMapNameElementCompare &) {}
    ~CGMapNameElementCompare() {}
    int operator()(const SGMapNameElement &a, const SGMapNameElement &b) const
    {
        if (a > b)
            return -1;
        if (b > a)
            return 1;
        return 0;
    }
};

typedef CHBSortedList<SGMapNameElement, CGMapNameElementCompare> CGMapNameElements;

#endif
