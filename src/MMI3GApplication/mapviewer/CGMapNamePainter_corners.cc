/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZTV16CGMapNamePainter=0x09a012e4 _ZN16CGMapNamePainterC1Ev=0x092a2400 _ZN13CGMapNameRectC1Ev=0x080bbd60 _ZN13CGMapNameRectC1ERK14SGMapNamePointRK13SGMapNameSize=0x080bc2a0 _ZN21CGMapNamePaintContextC1Ei=0x092ad128 _ZN15CGMapNameMatrixC1Ev=0x08d59844 */
#define MAPNAME_FILE "s_09a00120"
#include "CGMapName.h"

struct SGMapNameCorner : SGMapNamePoint {
    SGMapNameCorner(int x, int y) : SGMapNamePoint(x, y) {}
    ~SGMapNameCorner() {}
};

struct SGMapNamePosition {
    SGMapNamePosition(double x, double y) : m_x(x), m_y(y) {}

    double m_x;
    double m_y;
};

class CGMapNameMatrix {
public:
    CGMapNameMatrix();
    CGMapNameMatrix &operator=(const CGMapNameMatrix &other)
    {
        m_xx = other.m_xx;
        m_xy = other.m_xy;
        m_x = other.m_x;
        m_yx = other.m_yx;
        m_yy = other.m_yy;
        m_y = other.m_y;
        return *this;
    }
    void apply(SGMapNamePoint &point) const __asm__("FUN_092a218c");

private:
    double m_xx;
    double m_xy;
    double m_x;
    double m_yx;
    double m_yy;
    double m_y;
};

class CGMapNamePaintContext {
public:
    CGMapNamePaintContext(int context);

private:
    int m_0[85];
};

class CGMapNamePainter {
public:
    CGMapNamePainter();
    virtual void slot0();
    virtual void slot1();
    virtual void toScreen(SGMapNamePoint &point);
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void toMap(SGMapNamePoint &point);

    void setMatrix(const CGMapNameMatrix &matrix) __asm__("FUN_092a220c");
    void boundingRect(const SGMapNameCorner *corners, CGMapNameRect *rect) __asm__("FUN_092a2290");
    void toMap(const CGMapNameRect &from, CGMapNameRect *to) __asm__("FUN_092a22f8");
    void toScreen(const CGMapNameRect &from, CGMapNameRect *to) __asm__("FUN_092a237c");

private:
    CGMapNameRect m_area;
    int m_20;
    int m_24;
    float m_28;
    int m_32;
    int m_36;
    CGMapNamePaintContext m_context;
    CGMapNameRect m_clip;
    CGMapNameMatrix m_matrix;
};

void CGMapNameMatrix::apply(SGMapNamePoint &point) const
{
    SGMapNamePosition position(m_xx * point.m_x + m_xy * point.m_y + m_x, m_yx * point.m_x + m_yy * point.m_y + m_y);
    point.m_x = (int)position.m_x;
    point.m_y = (int)position.m_y;
}

void CGMapNamePainter::setMatrix(const CGMapNameMatrix &matrix)
{
    m_matrix = matrix;
}

void CGMapNamePainter::boundingRect(const SGMapNameCorner *corners, CGMapNameRect *rect)
{
    if (corners) {
        int right = corners[3].m_x;
        int left = right;
        int bottom = corners[3].m_y;
        int top = bottom;
        for (int i = 0; i < 4; i++) {
            if (corners[i].m_x < left)
                left = corners[i].m_x;
            else if (corners[i].m_x > right)
                right = corners[i].m_x;
            if (corners[i].m_y < top)
                top = corners[i].m_y;
            else if (corners[i].m_y > bottom)
                bottom = corners[i].m_y;
        }
        rect->setCorners(left, top, right, bottom);
    }
}

void CGMapNamePainter::toMap(const CGMapNameRect &from, CGMapNameRect *to)
{
    SGMapNameCorner corners[4] = {SGMapNameCorner(from.x(), from.y()), SGMapNameCorner(from.x() + from.m_size.width(), from.y()),
                                  SGMapNameCorner(from.x() + from.m_size.width(), from.y() + from.m_size.height()), SGMapNameCorner(from.x(), from.y() + from.m_size.height())};
    for (int i = 0; i < 4; i++)
        toMap(corners[i]);
    boundingRect(corners, to);
}

void CGMapNamePainter::toScreen(const CGMapNameRect &from, CGMapNameRect *to)
{
    SGMapNameCorner corners[4] = {SGMapNameCorner(from.x(), from.y()), SGMapNameCorner(from.x() + from.m_size.width(), from.y()),
                                  SGMapNameCorner(from.x() + from.m_size.width(), from.y() + from.m_size.height()), SGMapNameCorner(from.x(), from.y() + from.m_size.height())};
    for (int i = 0; i < 4; i++)
        toScreen(corners[i]);
    boundingRect(corners, to);
}

CGMapNamePainter::CGMapNamePainter()
    : m_20(0), m_24(0), m_28(0), m_32(0), m_36(0), m_context(0), m_clip(SGMapNamePoint(0, 0), SGMapNameSize(0, 0))
{
}
