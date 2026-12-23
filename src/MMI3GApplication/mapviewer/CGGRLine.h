#ifndef CGGRLINE_H
#define CGGRLINE_H

#pragma interface

#include "CGGRLineRenderer.h"
#include "CHBList.h"

SGGRPointDelta operator-(const SGGRLinePoint &a, const SGGRLinePoint &b) __asm__("FUN_08d0ba98");

struct SGGRColor {
    unsigned m_value;
};

struct SGGRLineBounds {
    SGGRLineBounds();
    void include(const SGGRPosition &point) __asm__("FUN_08d0ba20");

    SGGRPosition m_from;
    SGGRPosition m_to;
};

class CGGRPrimitive;

class CGGRPrimitiveOwner {
public:
    void add(CGGRPrimitive *primitive) __asm__("FUN_092f30a4");
};

class CGGRPrimitive {
public:
    CGGRPrimitive(CGGRPrimitiveOwner *owner, const SGGRColor &color, const SGGRLineBounds &bounds);

protected:
    CGGRPrimitiveOwner *m_owner;
    CGGRPrimitive *m_next;
    CGGRPrimitive *m_nextInList;
    int m_12;
    SGGRColor m_color;
    SGGRLineBounds m_bounds;
};

struct SGGRShortPosition {
    SGGRShortPosition() : m_x(0), m_y(0) {}

    short m_x;
    short m_y;
};

struct SGGRShortPoint {
    SGGRShortPoint();
    void set(const SGGRPosition &position)
    {
        short x = position.m_x;
        short y = position.m_y;
        m_position.m_x = x;
        m_position.m_y = y;
        m_flags = 0;
    }
    SGGRPosition position() const { return SGGRPosition(m_position.m_x, m_position.m_y); }

    SGGRShortPosition m_position;
    short m_flags;
};

class CGColor;
class CGGROffset;

struct SGGROutline {
    SGGROutline(unsigned short *indices) : m_indices(indices), m_count(0), m_isEdge(1) {}

    unsigned short *m_indices;
    int m_count;
    int m_isEdge;
};

class CGGRPolygon : public CGGRPrimitive {
public:
    CGGRPolygon(const CHBList<SGGRPosition> &points, int type, CGGRPrimitiveOwner *owner, const SGGRColor &color);
    void updateBounds() __asm__("FUN_092f442c");
    void drawOutline(SGGRDrawContext *context, const CGColor &fill, const CGColor &border, const CGColor &shadow,
                     const CGGROffset &offset) const __asm__("FUN_092f407c");

private:
    enum { Triangles = 4, TriangleStrip = 5, TriangleFan = 6 };

    static int isEdge(const SGGRShortPoint *point) { return ((unsigned short)point->m_flags >> 7) & 1; }
    void addOutlinePoint(SGGRDrawContext *context, unsigned short index, int isEdge, SGGROutline &outline, const CGColor &fill,
                         const CGColor &border, const CGColor &shadow, const CGGROffset &offset) const __asm__("FUN_092f3e2c");

    SGGRShortPoint *m_points;
    unsigned m_count;
    unsigned m_type;
    int m_isOwner;
};

class CGGRLine : public CGGRPrimitive {
public:
    CGGRLine(SGGRLinePoint *points, unsigned count, CGGRPrimitiveOwner *owner, const SGGRColor &color, const SGGRLineBounds &bounds);
    CGGRLine(const CHBList<SGGRPosition> &points, CGGRPrimitiveOwner *owner, const SGGRColor &color);
    void updateLongest() __asm__("FUN_092f3ae8");
    void updateVisibility(const SGGRDrawContext *context) __asm__("FUN_092f3bec");
    void updateBounds() __asm__("FUN_092f3c60");

private:
    SGGRLinePoint *m_points;
    unsigned m_count;
    int m_isOwner;
    CGGRValue m_longest;
};

#endif
