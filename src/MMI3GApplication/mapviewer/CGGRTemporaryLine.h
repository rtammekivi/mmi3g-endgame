#ifndef CGGRTEMPORARYLINE_H
#define CGGRTEMPORARYLINE_H

#pragma interface

#include "CGGRLineStyle.h"
#include "CGGRTransform.h"

extern const char fileCGGRTemporaryLineContainer[] __asm__("s_09a0a340");

struct SGGRLinePoint {
    void set(const SGGRPosition &position)
    {
        m_x = position.m_x;
        m_y = position.m_y;
        m_isVisible = 0;
    }
    SGGRLinePoint &operator=(const SGGRLinePoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        m_isVisible = other.m_isVisible;
        return *this;
    }
    operator const SGGRPosition &() const { return *(const SGGRPosition *)this; }

    int m_x;
    int m_y;
    int m_isVisible;
};

int operator==(const SGGRPosition &a, const SGGRPosition &b) __asm__("FUN_0925601e");

struct SGGRLineBounds {
    SGGRLineBounds();
    void include(const SGGRPosition &position) __asm__("FUN_08d0ba20");

    SGGRPosition m_from;
    SGGRPosition m_to;
};

class CGGRLine {
public:
    unsigned count() const { return m_count; }
    SGGRLinePoint *points() const
    {
        if (!m_count)
            hbAssertFailed(321, fileCGGRTemporaryLineContainer);
        return m_points;
    }

private:
    int m_0[9];
    SGGRLinePoint *m_points;
    int m_count;
};

class CGGRInvalidArea {
public:
    void add(const SGGRLineBounds &bounds, int border) __asm__("FUN_092d48a4");
};

class CGGRTemporaryLine {
public:
    int border() const __asm__("FUN_092f1ddc");
    void setPriority(int priority, const CGGRTransform &transform, CGGRInvalidArea *area) __asm__("FUN_092f1e74");
    void setPosition(const SGGRPosition &position, int index, const CGGRTransform &transform, CGGRInvalidArea *area)
        __asm__("FUN_092f1f18");
    void setPassedStyle(CGGRLineStyle *style, const CGGRTransform &transform, CGGRInvalidArea *area) __asm__("FUN_092f2100");
    void setStyle(CGGRLineStyle *style, const CGGRTransform &transform, CGGRInvalidArea *area) __asm__("FUN_092f21d8");
    virtual ~CGGRTemporaryLine();

private:
    int m_4;
    CGGRLine *m_line;
    int m_12[4];
    int m_priority;
    int m_32[2];
    CGGRLineStyle *m_style;
    CGGRLineStyle *m_passedStyle;
    int m_position;
};

#endif
