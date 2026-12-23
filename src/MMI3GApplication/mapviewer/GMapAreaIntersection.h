#ifndef GMAPAREAINTERSECTION_H
#define GMAPAREAINTERSECTION_H

typedef unsigned char UInt8;
typedef unsigned short UInt16;

struct CScreenPoint {
    CScreenPoint(int x, int y) : m_x(x), m_y(y) {}
    CScreenPoint(const CScreenPoint &other) : m_x(other.m_x), m_y(other.m_y) {}

    int m_x;
    int m_y;
};

struct CScreenRect {
    CScreenPoint m_origin;
    int m_width;
    int m_height;
};

typedef int (*TSegmentRegions)(const CScreenPoint &min, const CScreenPoint &from, const CScreenPoint &to, const CScreenPoint &max);

enum { Region_All = 0xff };

static inline unsigned classify(int value, int min, int max)
{
    unsigned side = value >= min;
    if (value > max)
        side |= 2;
    return side;
}

static inline unsigned classify(const CScreenPoint &point, const CScreenPoint &min, const CScreenPoint &max)
{
    return classify(point.m_y, min.m_y, max.m_y) << 2 | classify(point.m_x, min.m_x, max.m_x);
}

#endif
