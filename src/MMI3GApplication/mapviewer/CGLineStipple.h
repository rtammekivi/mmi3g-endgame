#ifndef CGLINESTIPPLE_H
#define CGLINESTIPPLE_H

#pragma interface

#include "CG3dGeometry.h"

struct CGLineColor {
    float m_red;
    float m_green;
    float m_blue;
    float m_alpha;
};

class CGLineStipple {
public:
    float m_length;

    CGLineStipple();
    CGLineStipple(unsigned pattern, float length);
    void restart() __asm__("FUN_080c49c4");
    void advance(float distance) __asm__("FUN_080c4a18");
    float length() const { return m_length; }
    const CGLineColor &color() const { return m_color; }
    void setColor(const CGLineColor *color)
    {
        if (color) {
            m_color.m_red = color->m_red;
            m_color.m_green = color->m_green;
            m_color.m_blue = color->m_blue;
            m_color.m_alpha = color->m_alpha;
        }
    }

    void setLength(float length) { m_length = length; }
    void setPattern(unsigned pattern) { m_pattern = pattern; }
    int isStarted() const { return m_isStarted; }
    void stop() { m_isStarted = 0; }
    void start(const CG3dVertex &left, const CG3dVertex &leftEnd, const CG3dVertex &rightEnd, const CG3dVertex &right)
    {
        m_isStarted = 1;
        m_left = left;
        m_leftEnd = leftEnd;
        m_rightEnd = rightEnd;
        m_right = right;
    }

private:
    friend void drawStippledSegment(const CG3dVertex *vertices, CGLineStipple *stipple);
    friend void drawPolyline(const CG3dVertex *vertices, unsigned short amount, const CGLineColor *color,
                             CGLineStipple *stipple, float width, float offset, const CG3dPolyline *line);

    void reset()
    {
        m_run = runLength() * m_length;
        m_covered = 0.0f;
        m_left.clear();
        m_leftEnd.clear();
        m_right.clear();
        m_rightEnd.clear();
        m_isStarted = 0;
        m_color.m_alpha = 1.0f;
    }
    int isSet() const { return (m_pattern & m_bit) != 0; }
    unsigned char runLength() const __asm__("FUN_080c4840");

    CGLineColor m_color;
    unsigned m_pattern;
    unsigned m_bit;
    float m_run;
    float m_covered;
    CG3dVertex m_left;
    CG3dVertex m_leftEnd;
    CG3dVertex m_right;
    CG3dVertex m_rightEnd;
    int m_isStarted;
};

void drawStippledSegment(const CG3dVertex *vertices, CGLineStipple *stipple) __asm__("FUN_080c4fb8");
void drawPolyline(const CG3dVertex *vertices, unsigned short amount, const CGLineColor *color, CGLineStipple *stipple,
                  float width, float offset, const CG3dPolyline *line) __asm__("FUN_080c534c");

#endif
