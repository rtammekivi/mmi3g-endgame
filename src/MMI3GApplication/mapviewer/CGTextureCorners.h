#ifndef CGTEXTURECORNERS_H
#define CGTEXTURECORNERS_H

#include "CHBSortedList.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char textureManagerFile[] __asm__("s_09a02840");

struct SGTextureSize {
    SGTextureSize() {}
    SGTextureSize(int width, int height) : m_width(width), m_height(height) {}
    SGTextureSize(const SGTextureSize &other) : m_width(other.m_width), m_height(other.m_height) {}
    int width() const { return m_width; }
    int height() const { return m_height; }

    int m_width;
    int m_height;
};

struct SGTexturePosition {
    SGTexturePosition() : m_x(0), m_y(0) {}
    SGTexturePosition(int x, int y) : m_x(x), m_y(y) {}
    SGTexturePosition(const SGTexturePosition &other) : m_x(other.m_x), m_y(other.m_y) {}

    int m_x;
    int m_y;
};

struct SGTextureArea {
    SGTextureArea(const SGTexturePosition &position, const SGTextureSize &size);
    int x() const { return m_x; }
    int y() const { return m_y; }
    int m_x;
    int m_y;
    SGTextureSize m_size;
};

struct SGTextureCorner {
    SGTextureCorner() {}
    SGTextureCorner(unsigned short x, unsigned short y) : m_x(x), m_y(y) {}

    void set(unsigned short x, unsigned short y)
    {
        m_x = x;
        m_y = y;
    }
    unsigned short x() const { return m_x; }
    unsigned short y() const { return m_y; }
    unsigned short operator[](int axis) const __asm__("FUN_092b0564");
    unsigned short &operator[](int axis) __asm__("FUN_092b05a8");
    SGTextureCorner operator-(const SGTextureCorner &other) const __asm__("FUN_092b009e");
    SGTextureCorner &operator=(const SGTextureCorner &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }

    unsigned short m_x;
    unsigned short m_y;
};

struct SGTexturePoint {
    SGTexturePoint(double x, double y) : m_x(x), m_y(y) {}
    double x() const { return m_x; }
    double y() const { return m_y; }

    double m_x;
    double m_y;
};

class CGTextureCorners {
public:
    unsigned short left() const { return m_from.x(); }
    unsigned short top() const { return m_from.y(); }
    unsigned short right() const { return m_to.x(); }
    unsigned short bottom() const { return m_to.y(); }
    int contains(const SGTexturePoint &position) const __asm__("FUN_092b1388");
    CGTextureCorners();
    CGTextureCorners(unsigned short left, unsigned short top, unsigned short right, unsigned short bottom);
    CGTextureCorners(const SGTextureArea &area);
    CGTextureCorners(const SGTextureCorner &from, const SGTextureCorner &to) { set(from, to); }
    CGTextureCorners(const CGTextureCorners &other)
    {
        m_from = other.m_from;
        m_to = other.m_to;
    }
    CGTextureCorners &operator=(const CGTextureCorners &other)
    {
        m_from = other.m_from;
        m_to = other.m_to;
        return *this;
    }
    int operator==(const CGTextureCorners &other) const
    {
        return m_from.x() == other.m_from.x() && m_to.x() == other.m_to.x() && m_from.y() == other.m_from.y() && m_to.y() == other.m_to.y();
    }

    void clear() __asm__("FUN_092afcc8");
    void set(const SGTextureArea &area) __asm__("FUN_092afc00");
    void set(const SGTextureCorner &from, const SGTextureCorner &to) __asm__("FUN_092afd8a");
    SGTextureCorner size() const __asm__("FUN_092b00c4");
    void add(const SGTextureCorner &corner) __asm__("FUN_092b05e4");
    void unite(const CGTextureCorners &other) __asm__("FUN_092b0fe4");
    static int isOverlapping(const void *, const CGTextureCorners &a, const CGTextureCorners &b) __asm__("FUN_092afd30");
    static int commonSide(const void *, const CGTextureCorners &a, const CGTextureCorners &b) __asm__("FUN_092afdb0");

    SGTextureCorner m_from;
    SGTextureCorner m_to;
};

class CGTextureAreaList : public CHBList<CGTextureCorners> {
public:
    CGTextureAreaList();
    ~CGTextureAreaList();
    void splitBeside(const CGTextureCorners &area, const SGTextureSize &size, CGTextureCorners &first, CGTextureCorners &second) __asm__("FUN_092b0244");
    void splitBelow(const CGTextureCorners &area, const SGTextureSize &size, CGTextureCorners &first, CGTextureCorners &second) __asm__("FUN_092b0308");
    unsigned short smaller(const CGTextureCorners &first, const CGTextureCorners &second) __asm__("FUN_092b03d0");
    unsigned short waste(int index, const SGTextureSize &size) __asm__("FUN_092b0424");
    int findBest(const SGTextureSize &size) __asm__("FUN_092b04c0");
    int isCovered(const CGTextureCorners &outer, const CGTextureCorners &inner) __asm__("FUN_092b13e4");
    bool isEmpty() const { return m_count == 0; }
    void release(const CGTextureCorners &area) __asm__("FUN_092b1984");
    int subtractFrom(CHBList<CGTextureCorners> &parts) __asm__("FUN_092b14fc");
    CGTextureAreaList &operator=(const CGTextureAreaList &other) __asm__("FUN_092b1ce8");
    int mergeNeighbours() __asm__("FUN_092b0cd0");
    void add(const CGTextureCorners &area) __asm__("FUN_092b1040");
    void split(int index, const SGTextureSize &size) __asm__("FUN_092b116c");
    int take(const SGTextureSize &size, SGTexturePosition &position) const __asm__("FUN_092b124c");
};

struct CGTextureEntry {
    unsigned m_texture;
    int m_4;
    CGTextureAreaList m_areas;
};

struct CGTextureCompare {
    CGTextureCompare() {}
    CGTextureCompare(const CGTextureCompare &) {}
    int operator()(const CGTextureEntry &a, const CGTextureEntry &b) const
    {
        if (a.m_texture > b.m_texture)
            return -1;
        return a.m_texture < b.m_texture;
    }
};

#endif
