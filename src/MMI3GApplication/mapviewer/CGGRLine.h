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

class CGGRPolygon : public CGGRPrimitive {
public:
    CGGRPolygon(const CHBList<SGGRPosition> &points, int type, CGGRPrimitiveOwner *owner, const SGGRColor &color);
    void updateBounds() __asm__("FUN_092f442c");

private:
    SGGRShortPoint *m_points;
    unsigned m_count;
    int m_type;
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
