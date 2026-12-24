#ifndef CGGRSMOOTHLINE_H
#define CGGRSMOOTHLINE_H

#pragma interface

#include "CGGRFramebufferBackend.h"

static inline int fixedToInt(int value)
{
    return (short)(value >> 16);
}

static inline int fixedRatio(int numerator, int denominator)
{
    return denominator ? ((long long)numerator << 16) / denominator : 0;
}

static inline int fixedMultiply(int first, int second)
{
    return (long long)first * second >> 16;
}

class CGGRSmoothLine {
public:
    int start(const CGGRPoint &from, const CGGRPoint &to)
    {
        m_position = from;
        m_end = to;
        int x1 = m_end.m_x;
        int x0 = m_position.m_x;
        int width = x1 - x0;
        if (width < 0) {
            width = -width;
            m_step.m_x = -1;
        } else {
            m_step.m_x = 1;
        }
        int y1 = m_end.m_y;
        int y0 = m_position.m_y;
        int height = y1 - y0;
        if (height < 0) {
            height = -height;
            m_step.m_y = -1;
        } else {
            m_step.m_y = 1;
        }
        m_isHorizontal = width > height;
        if (m_isHorizontal ? width == 0.0f : height == 0.0f)
            return 0;
        if (!m_isHorizontal) {
            int slope = fixedRatio(width, height);
            m_position.m_y = (y0 + 0x7fff) & 0xffff0000;
            m_end.m_y = (y1 + 0x7fff) & 0xffff0000;
            if (m_step.m_y == -1) {
                m_position.m_y -= 0x10000;
                m_end.m_y -= 0x10000;
            }
            int offset = m_position.m_y - y0 + 0x8000;
            if (m_step.m_y != m_step.m_x)
                offset = -offset;
            m_position.m_x = x0 + fixedMultiply(offset, slope);
            m_gradient = slope;
            m_remaining = fixedToInt(m_end.m_y - m_position.m_y);
            if (m_remaining < 0)
                m_remaining = -m_remaining;
            m_position.m_y = fixedToInt(m_position.m_y);
            m_error = m_position.m_x + 0x8000;
            if (m_step.m_x == -1)
                m_error = ~m_error;
            m_position.m_x = fixedToInt(m_position.m_x - 0x8000);
            if ((m_gradient == 0) & (width != height))
                m_step.m_x = 0;
        } else {
            int slope = fixedRatio(height, width);
            m_position.m_x = (x0 + 0x7fff) & 0xffff0000;
            m_end.m_x = (x1 + 0x7fff) & 0xffff0000;
            if (m_step.m_x == -1) {
                m_position.m_x -= 0x10000;
                m_end.m_x -= 0x10000;
            }
            int offset = m_position.m_x - x0 + 0x8000;
            if (m_step.m_y != m_step.m_x)
                offset = -offset;
            m_position.m_y = y0 + fixedMultiply(offset, slope);
            m_gradient = slope;
            m_remaining = fixedToInt(m_end.m_x - m_position.m_x);
            if (m_remaining < 0)
                m_remaining = -m_remaining;
            m_position.m_x = fixedToInt(m_position.m_x);
            m_error = m_position.m_y + 0x8000;
            if (m_step.m_y == -1)
                m_error = ~m_error;
            m_position.m_y = fixedToInt(m_position.m_y - 0x8000);
            if ((m_gradient == 0) & (width != height))
                m_step.m_y = 0;
        }
        m_end.m_y = fixedToInt(m_end.m_y);
        return 1;
    }
    int isHorizontal() const { return m_isHorizontal; }
    int x() const { return m_position.m_x; }
    int y() const { return m_position.m_y; }
    unsigned firstRowCoverage() const
    {
        unsigned coverage = m_error;
        if (m_step.m_y != -1)
            coverage ^= 0xffff;
        return coverage;
    }
    unsigned secondRowCoverage() const
    {
        unsigned coverage = m_error;
        if (m_step.m_y == -1)
            coverage ^= 0xffff;
        return coverage;
    }
    unsigned firstColumnCoverage() const
    {
        unsigned coverage = m_error;
        if (m_step.m_x != -1)
            coverage ^= 0xffff;
        return coverage;
    }
    unsigned secondColumnCoverage() const
    {
        unsigned coverage = m_error;
        if (m_step.m_x == -1)
            coverage ^= 0xffff;
        return coverage;
    }
    void stepHorizontally()
    {
        m_position.m_x += m_step.m_x;
        int error = m_error;
        m_error += m_gradient;
        if (m_error <= error)
            m_position.m_y += m_step.m_y;
    }
    void stepVertically()
    {
        m_position.m_y += m_step.m_y;
        int error = m_error;
        m_error += m_gradient;
        if (m_error <= error)
            m_position.m_x += m_step.m_x;
    }

    CGGRPoint m_position;
    CGGRPoint m_end;
    int m_isHorizontal;
    short m_gradient;
    unsigned short m_error;
    int m_remaining;
    CGGRPoint m_step;
};

#endif
