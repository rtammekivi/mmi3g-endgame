#ifndef CGMAPSTYLEOUTLINE_H
#define CGMAPSTYLEOUTLINE_H

#pragma interface

struct CScreenPoint {
    CScreenPoint() {}
    CScreenPoint(int x, int y) : m_x(x), m_y(y) {}
    ~CScreenPoint() {}
    CScreenPoint &operator=(const CScreenPoint &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }
    CScreenPoint operator+(const CScreenPoint &other) const { return CScreenPoint(m_x + other.m_x, m_y + other.m_y); }

    int m_x;
    int m_y;
};

struct CScreenSize {
    CScreenSize() {}
    CScreenSize(int width, int height) : m_width(width), m_height(height) {}
    ~CScreenSize() {}

    int m_width;
    int m_height;
};

struct CScreenRect {
    CScreenRect();
    CScreenRect(const CScreenPoint &position, const CScreenSize &size);
    CScreenRect &operator=(const CScreenRect &other) __asm__("FUN_080bbd40");
    CScreenRect &normalize() __asm__("FUN_080bc260");
    void setWidth(int width)
    {
        m_size.m_width = width;
        normalize();
    }
    void setHeight(int height)
    {
        m_size.m_height = height;
        normalize();
    }

    CScreenPoint m_position;
    CScreenSize m_size;
};

class CGMapFont;

class CGNameOutline {
public:
    CGNameOutline();
    void setFont(const CGMapFont *font) __asm__("FUN_08cfb654");
    void setBorder(int isBold, int width) __asm__("FUN_08cfb664");
    void measure(const unsigned *text, int maximalWidth, CScreenRect *area, int first, int kind)
        __asm__("FUN_08cfc458");

private:
    int m_reserved[10];
};

#endif
