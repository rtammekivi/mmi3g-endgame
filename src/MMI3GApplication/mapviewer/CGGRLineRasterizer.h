#ifndef CGGRLINERASTERIZER_H
#define CGGRLINERASTERIZER_H

struct CGGRFixedPoint {
    void round()
    {
        m_x = (short)((m_x + 0x7fff) >> 16);
        m_y = (short)((m_y + 0x7fff) >> 16);
    }

    int m_x;
    int m_y;
};

class CGGRLineRasterizer {
public:
    int drawThinLine(const CGGRFixedPoint &from, const CGGRFixedPoint &to) __asm__("FUN_0932c9f8");
    int drawWideLine(const CGGRFixedPoint &from, const CGGRFixedPoint &to) __asm__("FUN_0932c7d8");
    int width() const { return m_width; }

private:
    unsigned *m_pixels;
    unsigned m_color;
    int m_stride;
    int m_12[8];
    int m_width;
};

#endif
