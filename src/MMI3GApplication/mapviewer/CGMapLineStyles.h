#ifndef CGMAPLINESTYLES_H
#define CGMAPLINESTYLES_H

#pragma interface
#include "CGMapDrawContext.h"
#include "CHBList.h"
#include "CShortPoint.h"

class CGMapLineDirection {
public:
    CGMapLineDirection(float value) : m_value(value) {}
    CGMapLineDirection(const CGMapLineDirection &other) : m_value(other.m_value) {}
    ~CGMapLineDirection() {}
    CGMapLineDirection &operator=(const CGMapLineDirection &other)
    {
        m_value = other.m_value;
        return *this;
    }
    float value() const { return m_value; }

private:
    float m_value;
};

struct SGMapLineStyle {
    int m_width;
    int m_borderWidth;
    CGNameColor m_colors[2];
    int m_isEnabled;
    int m_pattern;
    CGMapLineDirection m_direction;
    int m_isRounded;
};

class CGMapLineRange : public CHBList<CShortPoint> {
public:
    CGMapLineRange(const CGMapLineRange &other);
    ~CGMapLineRange();
    CGMapLineRange &operator=(const CGMapLineRange &other) __asm__("FUN_092d2848");
};

class CGMapLineFlags {
public:
    CGMapLineFlags();
    CGMapLineFlags(const CGMapLineFlags &other);
    ~CGMapLineFlags();
    CGMapLineFlags &operator=(const CGMapLineFlags &other) __asm__("FUN_092d1d4c");

    signed char m_value[2];
};

struct SGMapLineEnd {
    int m_id;
    int m_4;
    CGMapLineRange m_range;
    int m_width;
    short m_size;
    CGMapLineFlags m_flags;
};

struct SGMapLineStyles {
    SGMapLineStyles();

    SGMapLineStyle m_bottomLine;
    SGMapLineStyle m_middleLine;
    SGMapLineStyle m_topLine;
    SGMapLineEnd m_ends[2];
    int m_160;
    CGNameColor m_shadowColor;
};

class CGMapLineDevice {
public:
    virtual void device0();
    virtual void device1();
    virtual int allocateLineStyle(const SGMapLineStyles &styles);
    virtual void setLineStyle(int style, const SGMapLineStyles &styles);
    virtual void device4();
    virtual void device5();
    virtual void device6();
    virtual void device7();
    virtual void device8();
    virtual void device9();
    virtual void device10();
    virtual void device11();
    virtual void device12();
    virtual void device13();
    virtual void device14();
    virtual void device15();
    virtual void device16();
    virtual void device17();
    virtual void drawLine(const CHBList<CGNamePoint> &points, int style, int isClosed);
};

struct SGMapStyleTrace {
    int m_width;
    int m_borderWidth;
    unsigned m_color;
    unsigned m_borderColor;
    unsigned m_flags;
    int m_pattern;
};

struct SGMapStyleTraces {
    SGMapStyleTrace m_line;
    SGMapStyleTrace m_background;
    SGMapStyleTrace m_foreground;
};

struct SGMapStyleTracesEntry {
    unsigned m_from;
    unsigned m_to;
    SGMapStyleTraces m_traces;
};

#endif
