#ifndef CG3DRECTANGLESET_H
#define CG3DRECTANGLESET_H

#include "CGSceneryTileLists.h"

struct CGPixel {
    CGPixel(int x, int y) : m_x(x), m_y(y) {}
    CGPixel(const CGPixel &other) : m_x(other.m_x), m_y(other.m_y) {}
    CGPixel &operator=(const CGPixel &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        return *this;
    }
    int x() const { return m_x; }
    int y() const { return m_y; }

    int m_x;
    int m_y;
};

struct CG3DPoint {
    CG3DPoint(double x, double y) : m_x(x), m_y(y) {}
    double x() const { return m_x; }
    double y() const { return m_y; }

    double m_x;
    double m_y;
};

struct CG3DRectangle {
    enum { NotAdjacent, Top, Left, Bottom, Right };

    CG3DRectangle();
    CG3DRectangle(int left, int top, int right, int bottom);
    CG3DRectangle(const CGPixel &topLeft, const CGPixel &bottomRight);
    CG3DRectangle(const CScreenRect &area);
    int left() const { return m_topLeft.m_x; }
    int top() const { return m_topLeft.m_y; }
    int right() const { return bottomRight().x(); }
    int bottom() const { return bottomRight().y(); }
    const CGPixel &bottomRight() const { return m_bottomRight; }
    CGPixel &bottomRight() { return m_bottomRight; }
    int area() const
    {
        CGPixel extent = size();
        return extent.x() * extent.y();
    }
    CGPixel size() const;
    void unite(const CG3DRectangle &other);
    void include(const CGPixel &point);
    int contains(const CG3DPoint &position) const;

    CGPixel m_topLeft;
    CGPixel m_bottomRight;
};

typedef CHBList<CG3DRectangle> CG3DRectangleList;

template <> CG3DRectangleList::CHBList();
template <> CG3DRectangleList::~CHBList();
template <> CG3DRectangle &CG3DRectangleList::operator[](int i);
template <> void CG3DRectangleList::reserve(int n);

class CG3DRectangleSet : public CG3DRectangleList {
public:
    CG3DRectangleSet();
    CG3DRectangleSet(const CG3DRectangleSet &other);
    ~CG3DRectangleSet();
    bool isEmpty() const { return m_count == 0; }
    const CG3DRectangleList &rectangles() const __asm__("FUN_09312e5e");
    void add(const CG3DRectangle &rectangle);
    void merge(const CG3DRectangle &rectangle);
    void subtract(const CG3DRectangle &rectangle) __asm__("FUN_0931a3b8");
    int subtractFrom(CG3DRectangleList &parts);
    int cut(const CG3DRectangle &rectangle);
    int edgeCollapse();
    int allocate(const CGPixel &size, CGPixel &position);
    int findBest(const CGPixel &size);
    void split(int index, const CGPixel &size);
    int wastedArea(int index, const CGPixel &size);
    void splitRows(const CG3DRectangle &area, const CGPixel &size, CG3DRectangle &side, CG3DRectangle &below);
    void splitColumns(const CG3DRectangle &area, const CGPixel &size, CG3DRectangle &below, CG3DRectangle &side);
    int smallerArea(const CG3DRectangle &a, const CG3DRectangle &b);
    int isOverlapping(const CG3DRectangle &a, const CG3DRectangle &b);
    int adjacentEdge(const CG3DRectangle &a, const CG3DRectangle &b);
    int isCovered(const CG3DRectangle &outer, const CG3DRectangle &inner);
};

#endif
