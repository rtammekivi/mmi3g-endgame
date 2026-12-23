#ifndef CGGRLINERENDERER_H
#define CGGRLINERENDERER_H

#pragma interface

#include "CGGRDrawContext.h"

struct SGGRPointDelta {
    SGGRPointDelta() {}
    SGGRPointDelta(int x, int y) : m_x(x), m_y(y) {}
    SGGRPointDelta(const SGGRPointDelta &other) : m_x(other.m_x), m_y(other.m_y) {}
    float length() const __asm__("FUN_092b37a0");
    SGGRPointDelta operator-() const __asm__("FUN_092b4b9c");

    int m_x;
    int m_y;
};

enum EGGRVertexKind { eVertexPlain, eVertexStart, eVertexTextured };

class CGGRLineRenderer {
public:
    enum { CapCount = 12, CapPoints = 16, PointCount = CapCount * CapPoints };

    CGGRLineRenderer();
    ~CGGRLineRenderer();
    void invalidate() __asm__("FUN_092b4330");
    static void setStackSize(int size) __asm__("FUN_092b38c4");

private:
    void reserve() __asm__("FUN_092b4aa0");
    int capPoint(int cap, int direction, const SGGRDrawContext &context) __asm__("FUN_092b4354");
    void addCap(CGGRValue x, CGGRValue y, int cap, const SGGRDrawContext &context, const unsigned char *points, int count) __asm__("FUN_092b43d8");
    void addStartCap(CGGRValue x, CGGRValue y, int cap, const SGGRDrawContext &context) __asm__("FUN_092b45a8");
    void addEndCap(CGGRValue x, CGGRValue y, int cap, const SGGRDrawContext &context) __asm__("FUN_092b4698");
    void addTexturedCap(CGGRValue x, CGGRValue y, CGGRValue nextX, CGGRValue nextY, const SGGRPointDelta &delta, const SGGRDrawContext &context, int isFirst, int isLast) __asm__("FUN_092b4788");
    void drawBorders(const SGGRDrawContext &context) __asm__("FUN_092b493c");
    void setPointers(int stride, const float *vertices, const SGGRDrawContext &context) __asm__("FUN_092b3a90");
    void drawVertices(const SGGRDrawContext &context) __asm__("FUN_092b3b1c");

    void put(const float &value)
    {
        float *next = m_next++;
        *next = value;
    }
    void addPoint(const CGGRValue &x, const CGGRValue &y)
    {
        put(x.value());
        put(y.value());
    }
    void addPoint(const CGGRValue &x, const CGGRValue &y, const CGGRValue &s, const CGGRValue &t)
    {
        put(x.value());
        put(y.value());
        put(s.value());
        put(t.value());
    }
    void addPoint(const CGGRValue &x, const CGGRValue &y, const float &s, const float &t)
    {
        put(x.value());
        put(y.value());
        put(s);
        put(t);
    }
    void addPoint(const CGGRValue &x, const CGGRValue &y, const CGGRValue &s)
    {
        put(x.value());
        put(y.value());
        put(s.value());
    }
    void addVertex(const CGGRValue &x, const CGGRValue &y, int kind)
    {
        put(x.value());
        put(y.value());
        if (kind == eVertexTextured) {
            put(x.value());
            put(y.value());
        } else if (kind == eVertexStart) {
            put(CGGRValue(0).value());
        }
    }

    float *m_begin;
    float *m_next;
    int m_capacity;
    CGGRValue m_points[PointCount * 2];
    int m_isChanged[PointCount];
    CGGRValue m_scale[2];
    int m_2324;
    int m_count;
};

#endif
