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

struct CGGRSmoothPoint {
    void operator=(const CGGRPoint &point) { *(CGGRPoint *)this = point; }
    void operator=(const CGGRPointF &point) { *(CGGRPointF *)this = point; }

    union {
        int m_x;
        float m_realX;
    };
    union {
        int m_y;
        float m_realY;
    };
};

class CGGRSmoothLine {
public:
    int start(const CGGRPoint &from, const CGGRPoint &to)
    {
        m_position = from;
        m_end = to;
        return begin();
    }
    int start(const CGGRPointF &from, const CGGRPointF &to)
    {
        m_position = from;
        m_end = to;
        m_position.m_x = (int)(m_position.m_realX * 65536.0f);
        m_position.m_y = (int)(m_position.m_realY * 65536.0f);
        m_end.m_x = (int)(m_end.m_realX * 65536.0f);
        m_end.m_y = (int)(m_end.m_realY * 65536.0f);
        return begin();
    }
    int begin()
    {
        int width = m_end.m_x - m_position.m_x;
        if (width < 0) {
            width = -width;
            m_step.m_x = -1;
        } else {
            m_step.m_x = 1;
        }
        int height = m_end.m_y - m_position.m_y;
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
            int start = m_position.m_y;
            m_position.m_y = (m_position.m_y + 0x7fff) & 0xffff0000;
            m_end.m_y = (m_end.m_y + 0x7fff) & 0xffff0000;
            if (m_step.m_y == -1) {
                m_position.m_y -= 0x10000;
                m_end.m_y -= 0x10000;
            }
            int offset = m_position.m_y - start + 0x8000;
            if (m_step.m_y != m_step.m_x)
                offset = -offset;
            m_position.m_x += fixedMultiply(offset, slope);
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
            int start = m_position.m_x;
            m_position.m_x = (m_position.m_x + 0x7fff) & 0xffff0000;
            m_end.m_x = (m_end.m_x + 0x7fff) & 0xffff0000;
            if (m_step.m_x == -1) {
                m_position.m_x -= 0x10000;
                m_end.m_x -= 0x10000;
            }
            int offset = m_position.m_x - start + 0x8000;
            if (m_step.m_y != m_step.m_x)
                offset = -offset;
            m_position.m_y += fixedMultiply(offset, slope);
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

    CGGRSmoothPoint m_position;
    CGGRSmoothPoint m_end;
    int m_isHorizontal;
    short m_gradient;
    unsigned short m_error;
    int m_remaining;
    CGGRPoint m_step;
};

struct CGGRSolidPaint {
    static void blend(CGGRRaster &raster, int x, int y, unsigned coverage) { raster.blend(x, y, coverage); }
    static void blendNeighbour(CGGRRaster &raster, int x, int y, unsigned coverage) { raster.blendNeighbour(x, y, coverage); }
    static void advance(CGGRRaster &) {}
};

struct CGGRStipplePaint {
    static void blend(CGGRRaster &raster, int x, int y, unsigned coverage) { raster.blendStippled(x, y, coverage); }
    static void blendNeighbour(CGGRRaster &raster, int x, int y, unsigned coverage) { raster.blendNeighbourStippled(x, y, coverage); }
    static void advance(CGGRRaster &raster) { raster.advanceStipple(); }
};

static inline int outcode(int x, int y, const CGGRClipRect &clip)
{
    int code = (x <= clip.m_left ? 1 : 0) | (x >= clip.m_right ? 2 : 0) | (y <= clip.m_top ? 4 : 0) | (y >= clip.m_bottom ? 8 : 0);
    return code;
}

template <class Paint> static inline void drawClipped(CGGRRaster &raster, const CGGRClipRect &clip, CGGRSmoothLine &line)
{
    if (line.isHorizontal()) {
        while (line.m_remaining--) {
            if (line.x() >= clip.m_left && line.x() <= clip.m_right) {
                unsigned coverage = line.firstRowCoverage();
                if (line.y() >= clip.m_top && line.y() <= clip.m_bottom)
                    Paint::blend(raster, line.x(), line.y(), coverage);
                coverage = line.secondRowCoverage();
                int y = line.y() + 1;
                if (y >= clip.m_top && y <= clip.m_bottom)
                    Paint::blend(raster, line.x(), y, coverage);
            }
            line.stepHorizontally();
            Paint::advance(raster);
        }
    } else {
        while (line.m_remaining--) {
            if (line.y() >= clip.m_top && line.y() <= clip.m_bottom) {
                unsigned coverage = line.firstColumnCoverage();
                if (line.x() >= clip.m_left && line.x() <= clip.m_right)
                    Paint::blend(raster, line.x(), line.y(), coverage);
                coverage = line.secondColumnCoverage();
                int x = line.x() + 1;
                if (x >= clip.m_left && x <= clip.m_right)
                    Paint::blend(raster, x, line.y(), coverage);
            }
            line.stepVertically();
            Paint::advance(raster);
        }
    }
}

template <class Paint> static inline void drawUnclipped(CGGRRaster &raster, CGGRSmoothLine &line)
{
    if (line.isHorizontal()) {
        while (line.m_remaining--) {
            unsigned coverage = line.firstRowCoverage();
            Paint::blend(raster, line.x(), line.y(), coverage);
            coverage = line.secondRowCoverage();
            Paint::blendNeighbour(raster, line.x(), line.y() + 1, coverage);
            line.stepHorizontally();
            Paint::advance(raster);
        }
    } else {
        while (line.m_remaining--) {
            unsigned coverage = line.firstColumnCoverage();
            Paint::blend(raster, line.x(), line.y(), coverage);
            coverage = line.secondColumnCoverage();
            Paint::blendNeighbour(raster, line.x() + 1, line.y(), coverage);
            line.stepVertically();
            Paint::advance(raster);
        }
    }
}

static inline int pointCode(const CGGRPoint &point, const CGGRClipRect &clip)
{
    return outcode(fixedToInt(point.m_x), fixedToInt(point.m_y), clip);
}

static inline int pointCode(const CGGRPointF &point, const CGGRClipRect &clip)
{
    return outcode((int)point.m_x, (int)point.m_y, clip);
}

template <class Paint, class Point> static inline void drawRasterLine(CGGRRaster &raster, const CGGRClipRect &clip, const Point &from, const Point &to)
{
    int first = pointCode(from, clip);
    int last = pointCode(to, clip);
    if (first & last)
        return;
    CGGRSmoothLine line;
    if (!line.start(from, to))
        return;
    if (first | last) {
        drawClipped<Paint>(raster, clip, line);
    } else {
        drawUnclipped<Paint>(raster, line);
    }
}

#endif
