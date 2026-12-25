#ifndef CGGR25DFRAMEBUFFERBACKENDFIXED_H
#define CGGR25DFRAMEBUFFERBACKENDFIXED_H

#pragma interface

#include "CGGR2DFramebufferBackend.h"
#include "CGMapProjection.h"

static inline int toFixed(int value)
{
    return value << 16;
}

static inline int fixedProduct(int first, int second)
{
    return (long long)first * second >> 16;
}

static inline int fixedQuotient(int numerator, int denominator)
{
    return ((long long)numerator << 16) / denominator;
}

class CGMatrix4 {
public:
    CGMatrix4();
    CGMatrix4(const CGMatrix4 &other);
    CGMatrix4 &operator=(const CGMatrix4 &other) __asm__("FUN_093c63da");
    CGMatrix4 operator*(const CGMatrix4 &other) const __asm__("FUN_093c6660");
    int operator==(const CGMatrix4 &other) const __asm__("FUN_093c6990");
    CGMatrix4 inverse() const __asm__("FUN_093c6bf4");
    void set(float value, int row, int column) __asm__("FUN_093c640c");
    CGMatrix4 &setDiagonal(float value) __asm__("FUN_093c6494");
    void setScale(float x, float y, float z) __asm__("FUN_093c64d4");
    void setTranslation(const CGProjectionVector &offset) __asm__("FUN_093c6734");
    void set(const CGMatrix3 &matrix)
    {
        set(matrix.at(0, 0), 0, 0);
        set(matrix.at(0, 1), 0, 1);
        set(0.0f, 0, 2);
        set(matrix.at(0, 2), 0, 3);
        set(matrix.at(1, 0), 1, 0);
        set(matrix.at(1, 1), 1, 1);
        set(0.0f, 1, 2);
        set(matrix.at(1, 2), 1, 3);
        set(0.0f, 2, 0);
        set(0.0f, 2, 1);
        set(1.0f, 2, 2);
        set(0.0f, 2, 3);
        set(0.0f, 3, 0);
        set(0.0f, 3, 1);
        set(0.0f, 3, 2);
        set(1.0f, 3, 3);
    }
    void multiply(const CGMatrix4 &other) { *this = *this * other; }
    float at(int row, int column) const { return m_values[column][row]; }

private:
    float m_values[4][4];
};

class CGScaleMatrix : public CGMatrix4 {
public:
    CGScaleMatrix(float x, float y, float z) { setScale(x, y, z); }
};

class CGTranslationMatrix : public CGMatrix4 {
public:
    CGTranslationMatrix(const CGProjectionVector &offset) { setTranslation(offset); }
    static CGMatrix4 create(const CGProjectionVector &offset)
    {
        CGMatrix4 matrix;
        matrix.setTranslation(offset);
        return matrix;
    }
};

struct CGGRMatrixState {
    CGGRMatrixState() : m_isChanged(1) {}

    CGMatrix4 m_matrix;
    int m_isChanged;
};

struct CGGRFixedTransform {
    CGGRFixedTransform()
    {
        m_a = 0x10000;
        m_b = 0;
        m_d = 0x10000;
        m_c = 0;
        m_x = 0;
        m_y = 0;
    }
    static int toFixed(float value) { return (int)(value * 65536.0f); }
    void set(const CGMatrix4 &matrix)
    {
        m_a = toFixed(matrix.at(0, 0));
        m_b = toFixed(matrix.at(0, 1));
        m_c = toFixed(matrix.at(1, 0));
        m_d = toFixed(matrix.at(1, 1));
        m_x = toFixed(matrix.at(0, 3));
        m_y = toFixed(matrix.at(1, 3));
    }

    int m_a;
    int m_b;
    int m_c;
    int m_d;
    int m_x;
    int m_y;
};

struct CGGRFixedViewport {
    CGGRFixedViewport() : m_x(0), m_y(0), m_width(0), m_height(0) {}

    int m_x;
    int m_y;
    int m_width;
    int m_height;
};

struct CGGRPerspectiveRow {
    int m_scale;
    int m_y;
};

struct CGGRPerspectiveTable {
    CGGRPerspectiveTable() : m_rows(0), m_size(0) {}
    ~CGGRPerspectiveTable()
    {
        if (m_rows)
            hbFree(m_rows);
    }
    int resize(unsigned size) __asm__("FUN_0932ace0");
    unsigned size() const { return m_size; }
    const CGGRPerspectiveRow &operator[](unsigned index) const { return m_rows[index]; }

    CGGRPerspectiveRow *m_rows;
    unsigned m_size;
};

struct CGGRPerspectiveClip {
    CGGRPerspectiveClip();

    int m_left;
    int m_near;
    int m_right;
    int m_far;
};

static inline void assignCoordinate(int &to, int from)
{
    to = from;
}

struct CGGRPerspectiveVertex {
    enum EUninitialized { Uninitialized };

    CGGRPerspectiveVertex(EUninitialized) {}
    CGGRPerspectiveVertex()
    {
        m_ground.m_x = 0;
        m_ground.m_y = 0;
        m_verticalCode = 0;
        m_horizontalCode = 0;
    }

    void setGround(int x, int y)
    {
        m_ground.m_x = x;
        m_ground.m_y = y;
    }
    void setGround(CGGRPerspectiveVertex &other)
    {
        assignCoordinate(m_point.m_x, other.m_ground.m_x);
        assignCoordinate(m_point.m_y, other.m_ground.m_y);
        m_verticalCode = other.m_verticalCode;
        m_horizontalCode = other.m_horizontalCode;
    }

    CGGRPoint m_point;
    CGGRPoint m_ground;
    int m_verticalCode;
    int m_horizontalCode;
};

struct CGGRLineMethod {
    typedef void (*Function)(char *object, const CGGRPoint &from, const CGGRPoint &to);

    int m_function;
    int m_adjustment;
};

void fillRasterTriangle(CGGRRaster *raster, const CGGRPoint &first, const CGGRPoint &second, const CGGRPoint &third)
    __asm__("FUN_0932a474");

class CGGR25DFramebufferBackendFixed : public CGGRFramebufferBackend {
public:
    typedef CGGRLineMethod LineDrawer;

    enum { Left = 1, Right = 2, Far = 4, Near = 8 };

    CGGR25DFramebufferBackendFixed();
    virtual ~CGGR25DFramebufferBackendFixed();
    void classify(CGGRPerspectiveVertex &vertex) const __asm__("FUN_09328cc0");
    void disable(int capability) __asm__("FUN_09328d34");
    void clearOption(int option) __asm__("FUN_09328d68");
    void updateTransform() __asm__("FUN_09328d90");
    void enable(int capability) __asm__("FUN_09328e04");
    void setOption(int option) __asm__("FUN_09328e44");
    int updateInverse() __asm__("FUN_09328e68");
    void loadIdentity() __asm__("FUN_09328ed0");
    void loadMatrix(const CGMatrix3 &matrix) __asm__("FUN_09328f04");
    void matrixMode(int mode) __asm__("FUN_09329058");
    void multMatrix(const CGMatrix3 &matrix) __asm__("FUN_093290ac");
    void multMatrix(const CGMatrix4 &matrix) __asm__("FUN_09329200");
    void multMatrix(const float *values) __asm__("FUN_09329244");
    void scale(float x, float y, float z) __asm__("FUN_09329398");
    void translate(float x, float y, float z) __asm__("FUN_09329410");
    int clipHorizontally(CGGRPerspectiveVertex &from, CGGRPerspectiveVertex &to) const __asm__("FUN_09329488");
    int verticalCode(const CGGRPoint &point) const __asm__("FUN_093295d4");
    int clipVertically(CGGRPerspectiveVertex &from, CGGRPerspectiveVertex &to) const __asm__("FUN_09329600");
    void drawLine(CGGRPerspectiveVertex &from, CGGRPerspectiveVertex &to) __asm__("FUN_09329784");
    int isInside(const CGGRPerspectiveVertex &vertex, unsigned plane) const __asm__("FUN_09329ba8");
    int intersect(const CGGRPerspectiveVertex &from, const CGGRPerspectiveVertex &to, unsigned plane, CGGRPerspectiveVertex &result) const
        __asm__("FUN_09329bfc");
    unsigned clipPolygon(unsigned count, CGGRPerspectiveVertex *vertices, unsigned plane) const __asm__("FUN_09329d9c");
    void fillTriangle(CGGRPerspectiveVertex &first, CGGRPerspectiveVertex &second, CGGRPerspectiveVertex &third)
        __asm__("FUN_0932a714");
    void setViewport(int x, int y, int width, int height) __asm__("FUN_09329ec0");
    void updateTable() __asm__("FUN_0932ad2c");
    void drawArrays(int mode, int first, int count) __asm__("FUN_0932b21c");
    void drawSky(unsigned color, const void *gradient, int mode) __asm__("FUN_09329f28");
    void setProjection(const CGMapProjection &projection) __asm__("FUN_09329f9c");

private:
    int horizontalCode(int x) const { return x < m_clipRange.m_left ? Left : x > m_clipRange.m_right ? Right : 0; }
    void selectLineDrawer() { m_drawLine = s_lineDrawers[m_flags.isSet(16)]; }
    void project(CGGRPerspectiveVertex &vertex) const
    {
        unsigned index = (short)((vertex.m_point.m_y - m_clipRange.m_near) >> 16);
        if (index >= m_table.size())
            index = m_table.size() - 1;
        vertex.m_point.m_x = fixedProduct(vertex.m_point.m_x, m_table[index].m_scale);
        vertex.m_point.m_y = m_table[index].m_y;
        vertex.m_horizontalCode = horizontalCode(vertex.m_point.m_x);
    }
    void toScreen(CGGRPoint &point) const
    {
        point.m_x = fixedProduct((point.m_x + 0x10000) >> 1, m_viewport.m_width) + m_viewport.m_x;
        point.m_y = m_height - (m_viewport.m_y + fixedProduct((point.m_y + 0x10000) >> 1, m_viewport.m_height));
    }
    void transform(CGGRPerspectiveVertex &vertex) const
    {
        int x = m_transform.m_x + fixedProduct(m_transform.m_a, vertex.m_ground.m_x) + fixedProduct(m_transform.m_c, vertex.m_ground.m_y);
        int y = m_transform.m_y + fixedProduct(m_transform.m_b, vertex.m_ground.m_x) + fixedProduct(m_transform.m_d, vertex.m_ground.m_y);
        vertex.m_ground.m_y = y;
        vertex.m_ground.m_x = x;
    }
    void transformPoint(CGGRPerspectiveVertex &vertex) const
    {
        transform(vertex);
        classify(vertex);
    }
    void setPolygon(CGGRPerspectiveVertex &first, CGGRPerspectiveVertex &second, CGGRPerspectiveVertex &third)
    {
        m_polygon[0].setGround(first);
        m_polygon[1].setGround(second);
        m_polygon[2].setGround(third);
    }
    void fillPolygon(unsigned count)
    {
        if (count > 2) {
            toScreen(m_polygon[0].m_point);
            toScreen(m_polygon[1].m_point);
            for (unsigned i = 2; i < count; i++) {
                toScreen(m_polygon[i].m_point);
                fillRasterTriangle(&m_raster, m_polygon[0].m_point, m_polygon[i - 1].m_point, m_polygon[i].m_point);
            }
        }
    }
    void drawVisibleLine(CGGRPoint &from, CGGRPoint &to)
    {
        toScreen(from);
        toScreen(to);
        CGGRLineMethod::Function draw = (m_drawLine.m_function & 1)
            ? *(CGGRLineMethod::Function *)(*(char **)((char *)this + m_drawLine.m_adjustment) + m_drawLine.m_function - 1)
            : (CGGRLineMethod::Function)m_drawLine.m_function;
        draw((char *)this + m_drawLine.m_adjustment, from, to);
    }

    static const LineDrawer s_lineDrawers[2];
    static const LineDrawer s_defaultLineDrawer;

    int m_height;
    CGGRPointBuffer<CGGRPerspectiveVertex> m_points;
    LineDrawer m_drawLine;
    CGGRMatrixState m_modelView;
    CGGRMatrixState m_projectionMatrix;
    CGGRMatrixState *m_current;
    CGMatrix4 m_inverse;
    CGMatrix4 m_inverted;
    CGMatrix4 m_combined;
    CGGRFixedTransform m_transform;
    CGGRFixedViewport m_viewport;
    CGGRPerspectiveTable m_table;
    CGGRPerspectiveClip m_clipRange;
    CGMapProjection m_projection;
    CGGRPerspectiveVertex m_polygon[7];
    int m_offset;
    int m_shift;
    int m_isTableOutdated;
    int m_horizon;
    int m_depth;
};

#endif
