#ifndef CGMAPNAMEMANAGERLISTS_H
#define CGMAPNAMEMANAGERLISTS_H

#pragma interface
#include "CHBSortedList.h"

struct SGMapNameMarker {
    int m_0[5];

    SGMapNameMarker();
    SGMapNameMarker &operator=(const SGMapNameMarker &other)
    {
        m_0[0] = other.m_0[0];
        m_0[1] = other.m_0[1];
        m_0[2] = other.m_0[2];
        m_0[3] = other.m_0[3];
        m_0[4] = other.m_0[4];
        return *this;
    }
};

struct SGMapNamePlace {
    int operator==(const SGMapNamePlace &other) const
    {
        return m_x == other.m_x && m_y == other.m_y && m_8 == other.m_8 && m_16 == other.m_16 && m_10 == other.m_10;
    }
    SGMapNamePlace() : m_x(0), m_y(0), m_8(0), m_10(0), m_12(0), m_16(0) {}

    int m_x;
    int m_y;
    unsigned short m_8;
    unsigned short m_10;
    int m_12;
    int m_16;
};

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

struct SGMapImageState {
    SGMapImageState &operator=(const SGMapImageState &other) __asm__("FUN_08d309fc");

    int m_first;
    int m_second;
    int m_isEmpty;
    short m_index;
    int m_16;
};

class CGMapNameImage {
public:
    CGMapNameImage();
    virtual ~CGMapNameImage();

protected:
    int m_type;
    int m_8;
};

class CGMapNameStyleImage : public CGMapNameImage {
public:
    CGMapNameStyleImage();
    CGMapNameStyleImage(const CGMapNameStyleImage &other) : CGMapNameImage(other), m_12(other.m_12) { m_state = other.m_state; }
    virtual ~CGMapNameStyleImage();

private:
    int m_12;
    SGMapImageState m_state;
};

#endif
