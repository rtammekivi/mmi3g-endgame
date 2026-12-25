#ifndef CGREGULARMESH_H
#define CGREGULARMESH_H

#include "CHBList.h"

class CGMeshPosition {
public:
    CGMeshPosition(int x, int y) : m_x(x), m_y(y) {}
    CGMeshPosition(const CGMeshPosition &other) : m_x(other.m_x), m_y(other.m_y) {}
    int x() const { return m_x; }
    int y() const { return m_y; }

    int m_x;
    int m_y;
};

class CGMeshIndex : public CGMeshPosition {
public:
    CGMeshIndex();
    CGMeshIndex(const CGMeshPosition &position, int level);
    CGMeshIndex &operator=(const CGMeshIndex &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        m_level = other.m_level;
        return *this;
    }
    void raiseToLevel(int level) __asm__("FUN_0935241e");
    bool operator<(const CGMeshIndex &other) const __asm__("FUN_09352460");
    int operator==(const CGMeshIndex &other) const __asm__("FUN_0935249a");
    int isValid() const __asm__("FUN_093524c4");
    int level() const { return m_level; }

    int m_level;
};

class CGMeshCells {
public:
    CGMeshCells(const CGMeshCells &other) : m_position(other.m_position), m_size(other.m_size) {}

    CGMeshPosition m_position;
    CGMeshPosition m_size;
};

class CGMeshArea {
public:
    CGMeshArea(const CGMeshArea &other)
        : m_x(other.m_x), m_y(other.m_y), m_width(other.m_width), m_height(other.m_height)
    {
    }

    float m_x;
    float m_y;
    float m_width;
    float m_height;
};

struct CGMeshVertex {
    float m_x;
    float m_y;
    float m_color[3];
    float m_reserved[3];
};

class CGRegularMesh {
public:
    void markLeftOf(float limit, CGMeshVertex *vertices, int count) __asm__("FUN_093524f4");
    void markRightOf(float limit, CGMeshVertex *vertices, int count) __asm__("FUN_09352560");
    void markAbove(float limit, CGMeshVertex *vertices, int count) __asm__("FUN_093525cc");
    void markBelow(float limit, CGMeshVertex *vertices, int count) __asm__("FUN_09352638");
};

class CGMeshIndexCache {
public:
    CGMeshIndexCache(const CGMeshPosition &size, int cellSize);
    int contains(const CGMeshIndex &index) const __asm__("FUN_093535c4");
    void remove(const CGMeshIndex &index) __asm__("FUN_09353640");
    void insert(const CGMeshIndex &index) __asm__("FUN_093536c4");
    int triangulateEdgeFlip(float *vertices, const CGMeshCells &cells, CGMeshArea area, const CGMeshArea &texture,
        float edgeY, float edgeX) const __asm__("FUN_093526d8");
    float &at(int x, int y) { return m_heights[(x & m_columnMask) + (y & m_rowMask) * m_size.m_x]; }

private:
    int positionOf(const CGMeshIndex &index) const
    {
        const int x = index.m_x;
        const int columns = m_size.m_x / m_cellSize;
        int column = x % columns;
        const int y = index.m_y;
        int row = y % (m_size.m_y / m_cellSize);
        return column + row * columns;
    }

    CGMeshPosition m_size;
    int m_cellSize;
    CHBList<CGMeshIndex> m_indices;
    float *m_heights;
    int m_columnMask;
    int m_rowMask;
    float m_scale;
};

#endif
