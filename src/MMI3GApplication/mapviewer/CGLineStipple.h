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
    CGLineStipple();
    CGLineStipple(float length, unsigned pattern);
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

private:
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
    unsigned char runLength() const __asm__("FUN_080c4840");

    float m_length;
    CGLineColor m_color;
    unsigned m_pattern;
    unsigned m_bit;
    float m_run;
    float m_covered;
    CG3dDirection m_left;
    CG3dDirection m_leftEnd;
    CG3dDirection m_right;
    CG3dDirection m_rightEnd;
    int m_isStarted;
};

#endif
