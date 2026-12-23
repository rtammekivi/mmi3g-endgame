/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */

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
    int m_0[11];
    int m_width;
};

class CGGRRasterLine {
public:
    void draw(const CGGRFixedPoint &from, const CGGRFixedPoint &to) __asm__("FUN_0932cc44");

private:
    int m_0[5];
    CGGRLineRasterizer m_rasterizer;
};

void CGGRRasterLine::draw(const CGGRFixedPoint &from, const CGGRFixedPoint &to)
{
    CGGRFixedPoint start = from;
    CGGRFixedPoint end = to;
    start.round();
    end.round();
    if (m_rasterizer.width() > 1)
        m_rasterizer.drawWideLine(start, end);
    else
        m_rasterizer.drawThinLine(start, end);
}
