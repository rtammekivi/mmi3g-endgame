#ifndef CGMAPSTYLETMCMARKERLISTS_H
#define CGMAPSTYLETMCMARKERLISTS_H

#pragma interface
#include "CHBSortedList.h"

struct SGMapTmcMarkerKey {
    SGMapTmcMarkerKey() : m_type(0), m_scale(0) {}
    SGMapTmcMarkerKey(signed char type, int scale) : m_type(type), m_scale(scale) {}
    int operator>(const SGMapTmcMarkerKey &other) const
    {
        if (m_type > other.m_type || (m_type == other.m_type && m_scale > other.m_scale))
            return true;
        return false;
    }

    signed char m_type;
    int m_scale;
};

struct CGMapTmcMarkerEntry {
    CGMapTmcMarkerEntry();
    CGMapTmcMarkerEntry(const SGMapTmcMarkerKey &key, const int &value);
    ~CGMapTmcMarkerEntry();
    CGMapTmcMarkerEntry &operator=(const CGMapTmcMarkerEntry &other) __asm__("FUN_09279228");

    SGMapTmcMarkerKey m_key;
    int m_value;
};

struct CGMapTmcMarkerCompare {
    CGMapTmcMarkerCompare() {}
    CGMapTmcMarkerCompare(const CGMapTmcMarkerCompare &) {}
    int operator()(const CGMapTmcMarkerEntry &a, const CGMapTmcMarkerEntry &b) const { return compare(a.m_key, b.m_key); }
    int compare(const SGMapTmcMarkerKey &a, const SGMapTmcMarkerKey &b) const
    {
        if (a > b)
            return -1;
        return b > a;
    }
};

typedef CHBSortedList<CGMapTmcMarkerEntry, CGMapTmcMarkerCompare> CGMapTmcMarkerList;

#endif
