#ifndef CGGRLINERENDERER_H
#define CGGRLINERENDERER_H

#pragma interface

#include "CGGRDrawContext.h"
#include "CGGRVertexArray.h"

struct SGGRPointDelta {
    SGGRPointDelta() {}
    SGGRPointDelta(int x, int y) : m_x(x), m_y(y) {}
    SGGRPointDelta(const SGGRPointDelta &other) : m_x(other.m_x), m_y(other.m_y) {}
    SGGRPointDelta &operator=(const SGGRPointDelta &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }
    float length() const __asm__("FUN_092b37a0");
    int largest() const __asm__("FUN_092f3858");
    SGGRPointDelta operator-() const __asm__("FUN_092b4b9c");

    int m_x;
    int m_y;
};

enum EGGRLineJoin { eJoinShifted, eJoinPlain, eJoinMitered };
enum EGGRVertexKind { eVertexPlain, eVertexStart, eVertexTextured };

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern "C" int abs(int value) __asm__("FUN_0804cdac");
extern "C" float sqrtf(float value) __asm__("FUN_08049788");

struct SGGRLinePoint {
    SGGRLinePoint() : m_x(0), m_y(0), m_isVisible(0) {}
    void set(const SGGRPosition &position)
    {
        m_x = position.m_x;
        m_y = position.m_y;
        m_isVisible = 0;
    }
    const SGGRPosition &position() const { return *(const SGGRPosition *)this; }

    int m_x;
    int m_y;
    int m_isVisible;
};

struct SGGRLinePoints {
    int m_0[9];
    SGGRLinePoint *m_points;
    unsigned m_count;
    int m_44;
    float m_longest;
};

class CGGRPointWalker {
public:
    CGGRPointWalker(const SGGRLinePoints &line, int isSimplified);
    void restart() __asm__("FUN_092f3708");
    int next() __asm__("FUN_092f37ec");
    CGGRValue startX() const { return CGGRValue(m_previous->m_x); }
    CGGRValue startY() const { return CGGRValue(m_previous->m_y); }
    CGGRValue x() const { return CGGRValue(m_current->m_x); }
    CGGRValue y() const { return CGGRValue(m_current->m_y); }
    CGGRValue length() const { return CGGRValue(m_delta.length()); }
    const SGGRPointDelta &delta() const { return m_delta; }
    int isAdded() const { return 0; }
    void skipHidden();

    const SGGRLinePoints *m_line;
    const SGGRLinePoint *m_end;
    const SGGRLinePoint *m_previous;
    const SGGRLinePoint *m_current;
    const int m_isSimplified;
    SGGRPointDelta m_delta;
};

class CGGRLineWalker {
public:
    CGGRLineWalker(const SGGRLinePoints &line, int isSimplified, CGGRValue longest);
    int advance(int isStart) __asm__("FUN_092f3874");
    void restart() __asm__("FUN_092f3a3c");
    int next() __asm__("FUN_092f3a70");
    const CGGRValue &startX() const { return m_startX; }
    const CGGRValue &startY() const { return m_startY; }
    const CGGRValue &x() const { return m_x; }
    const CGGRValue &y() const { return m_y; }
    CGGRValue length() const
    {
        CGGRValue deltaX(m_startX.value() - m_x.value());
        CGGRValue deltaY(m_startY.value() - m_y.value());
        return CGGRValue(sqrtf((deltaX * deltaX + deltaY * deltaY).value()));
    }
    const SGGRPointDelta &delta() const { return m_walker.m_delta; }
    int isAdded() const { return m_isAdded; }

    int m_0;
    CGGRPointWalker m_walker;
    CGGRValue m_startX;
    CGGRValue m_startY;
    CGGRValue m_x;
    CGGRValue m_y;
    CGGRValue m_stepX;
    CGGRValue m_stepY;
    int m_remaining;
    CGGRValue m_longest;
    int m_isAdded;
};

inline CGGRValue operator-(const CGGRValue &a, const CGGRValue &b)
{
    return CGGRValue(a.value() - b.value());
}

inline CGGRValue operator-(const CGGRValue &value)
{
    return CGGRValue(-value.value());
}

inline CGGRValue operator/(const CGGRValue &a, const CGGRValue &b)
{
    return CGGRValue(a.value() / b.value());
}

inline int operator==(const CGGRValue &a, const CGGRValue &b)
{
    return a.value() == b.value();
}

inline int operator!=(const CGGRValue &a, const CGGRValue &b)
{
    return a.value() != b.value();
}

inline int operator>(const CGGRValue &a, const CGGRValue &b)
{
    return a.value() > b.value();
}

inline int operator<(const CGGRValue &a, const CGGRValue &b)
{
    return a.value() < b.value();
}

inline int operator>=(const CGGRValue &a, const CGGRValue &b)
{
    return (a.value() >= b.value());
}

inline int operator<=(const CGGRValue &a, const CGGRValue &b)
{
    return (a.value() <= b.value());
}

class CGGRLineRenderer {
public:
    enum { CapCount = 12, CapPoints = 16, PointCount = CapCount * CapPoints };

    CGGRLineRenderer();
    ~CGGRLineRenderer();
    void invalidate() __asm__("FUN_092b4330");
    static void setStackSize(int size) __asm__("FUN_092b38c4");

private:
    void reserve() __asm__("FUN_092b4aa0");
    int capPoint(unsigned char cap, unsigned char direction, const SGGRDrawContext &context) __asm__("FUN_092b4354");
    void addCap(CGGRValue x, CGGRValue y, int cap, const SGGRDrawContext &context, const unsigned char *points, int count) __asm__("FUN_092b43d8");
    void addStartCap(CGGRValue x, CGGRValue y, unsigned char cap, const SGGRDrawContext &context) __asm__("FUN_092b45a8");
    void addEndCap(CGGRValue x, CGGRValue y, unsigned char cap, const SGGRDrawContext &context) __asm__("FUN_092b4698");
    void addTexturedCap(CGGRValue x, CGGRValue y, CGGRValue nextX, CGGRValue nextY, const SGGRPointDelta &delta, const SGGRDrawContext &context, int isFirst, int isLast) __asm__("FUN_092b4788");
    void joinNormal(const SGGRPointDelta &previousDelta, const SGGRPointDelta &delta, CGGRValue &x, CGGRValue &y) __asm__("FUN_092b38f0");
    void drawBorders(const SGGRDrawContext &context) __asm__("FUN_092b493c");
    void setPointers(int stride, const float *vertices, const SGGRDrawContext &context) __asm__("FUN_092b3a90");
    void drawVertices(const SGGRDrawContext &context) __asm__("FUN_092b3b1c");

    void draw(const SGGRLinePoints &line, const SGGRDrawContext &context, CGGRVertexArray &vertices, CGGRVertexArray &joints) __asm__("FUN_092ce150");
    void drawLines(const SGGRLinePoints &line, const SGGRDrawContext &context, CGGRVertexArray &vertices, CGGRVertexArray &joints) __asm__("FUN_092cdf24");
    void drawStrips(const SGGRLinePoints &line, const SGGRDrawContext &context) __asm__("FUN_092caff4");
    template <int IsPatterned, int Join>
    void drawStrips(const SGGRLinePoints &line, const SGGRDrawContext &context, int kind, int isLong, int isSimplified, const CGGRValue &longest);
    void addTriangle(const CGGRValue &x, const CGGRValue &y, const CGGRValue &nextX, const CGGRValue &nextY, const SGGRDrawContext &context, CGGRVertexArray &vertices) __asm__("FUN_092b3cdc");
    template <class Walker, int Kind>
    void drawLine(const SGGRLinePoints &line, const SGGRDrawContext &context, Walker &walker, CGGRVertexArray &vertices, CGGRVertexArray &joints);
    template <class Walker, int Kind, int IsShort>
    void addLine(const SGGRLinePoints &line, const SGGRDrawContext &context, Walker &walker, CGGRVertexArray &vertices, CGGRVertexArray &joints);
    template <class Walker, int IsPatterned, int Kind, int Join>
    void drawStrip(const SGGRLinePoints &line, const SGGRDrawContext &context, Walker &walker);
    template <class Walker>
    void drawJoints(const SGGRLinePoints &line, const SGGRDrawContext &context, Walker &walker, CGGRVertexArray &joints);
    template <int Kind, int IsShort>
    static void addVertex(CGGRVertexArray &vertices, const CGGRValue &x, const CGGRValue &y, const CGGRValue &position)
    {
        if (Kind == eVertexStart) {
            if (IsShort)
                vertices.addPoint(x.value(), y.value(), position.value());
            else
                vertices.addPoint(x.value(), y.value(), position.value(), position.value());
        } else
            vertices.addVertex(x.value(), y.value(), IsShort ? Kind : (int)eVertexTextured);
    }
    template <int Kind, int IsShort>
    void addVertex(const CGGRValue &x, const CGGRValue &y, const CGGRValue &position)
    {
        if (Kind == eVertexStart) {
            put(x.value());
            put(y.value());
            put(position.value());
            if (!IsShort)
                put(position.value());
        } else
            addVertex(x, y, IsShort ? Kind : (int)eVertexTextured);
    }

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

template <class Walker>
inline void endOf(const Walker &walker, CGGRValue &x, CGGRValue &y)
{
    x = walker.x();
    y = walker.y();
}

#endif
