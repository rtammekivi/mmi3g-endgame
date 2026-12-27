#ifndef CGGR2DFRAMEBUFFERBACKEND_H
#define CGGR2DFRAMEBUFFERBACKEND_H

#pragma interface

#include "CGGRFramebufferBackend.h"

void copyMemory(void *dst, const void *src, unsigned size) __asm__("FUN_08049910");

template <class T> struct CGGRPointBuffer {
    CGGRPointBuffer(const char *file) : m_points((T *)hbMalloc(50 * sizeof(T))), m_capacity(50)
    {
        if (!m_points)
            hbAssertFail(108, file);
    }
    ~CGGRPointBuffer()
    {
        if (m_points)
            hbFree(m_points);
    }
    int reserve(int capacity);
    int ensure(int capacity) { return capacity <= m_capacity || reserve(capacity); }
    T &operator[](int index) { return m_points[index]; }
    T *begin() { return m_points; }

    T *m_points;
    unsigned m_capacity;
};

class CGMatrix3 {
public:
    const double &at(int row, int column) const { return m_values[row][column]; }

private:
    double m_values[3][3];
};

class CGGRMatrix2D {
public:
    CGGRMatrix2D() : m_x(0.0f), m_y(0.0f)
    {
        m_values[0][0] = 1.0f;
        m_values[0][1] = 0.0f;
        m_values[1][0] = 0.0f;
        m_values[1][1] = 1.0f;
    }
    float &at(int row, int column) { return m_values[row][column]; }
    void setIdentity()
    {
        at(0, 0) = 1.0f;
        at(0, 1) = 0.0f;
        at(1, 0) = 0.0f;
        at(1, 1) = 1.0f;
    }
    void set(const CGMatrix3 &matrix)
    {
        m_x = matrix.at(0, 2);
        m_y = matrix.at(1, 2);
        at(0, 0) = matrix.at(0, 0);
        at(0, 1) = matrix.at(0, 1);
        at(1, 0) = matrix.at(1, 0);
        at(1, 1) = matrix.at(1, 1);
    }
    float x() const { return m_x; }
    float y() const { return m_y; }

    float m_values[2][2];
    float m_x;
    float m_y;
};

class CGGRFixedMatrix2D {
public:
    CGGRFixedMatrix2D()
    {
        m_x = 0;
        m_y = 0;
        setIdentity();
    }
    static int toFixed(float value) { return (int)(value * 65536.0f); }
    void setIdentity()
    {
        m_a = 0x10000;
        m_b = 0;
        m_c = 0;
        m_d = 0x10000;
    }
    void set(const CGMatrix3 &matrix)
    {
        m_x = toFixed(matrix.at(0, 2));
        m_y = toFixed(matrix.at(1, 2));
        m_a = toFixed(matrix.at(0, 0));
        m_b = toFixed(matrix.at(0, 1));
        m_c = toFixed(matrix.at(1, 0));
        m_d = toFixed(matrix.at(1, 1));
    }

    int m_a;
    int m_b;
    int m_c;
    int m_d;
    int m_x;
    int m_y;
};

class CGGR2DFramebufferBackendFloat : public CGGRFramebufferBackend {
public:
    typedef void (CGGR2DFramebufferBackendFloat::*LineDrawer)(const CGGRPointF &from, const CGGRPointF &to);

    CGGR2DFramebufferBackendFloat();
    virtual ~CGGR2DFramebufferBackendFloat();
    void beginFrame() __asm__("FUN_0932cd0c");
    void loadIdentity() __asm__("FUN_0932ce24");
    void popMatrix() __asm__("FUN_0932cf28");
    void enable(int capability) __asm__("FUN_0932cdb8");
    void disable(int capability) __asm__("FUN_0932cd48");
    void loadMatrix(const CGMatrix3 &matrix) __asm__("FUN_0932ce54");
    void multMatrix(const CGMatrix3 &matrix) __asm__("FUN_0932cebe");
    void drawArrays(int mode, int first, int count) __asm__("FUN_0932d508");
    void drawElements(int mode, int count, int type, const void *indices) __asm__("FUN_0932d35c");

private:
    void selectLineDrawer()
    {
        m_drawLine = s_lineDrawers[m_flags.isSet(8) * 2 + m_flags.isSet(16)];
    }

    typedef void (*LineFunction)(void *backend, const CGGRPointF &from, const CGGRPointF &to);
    struct LineTarget {
        int m_function;
        int m_offset;
    };
    void drawSegment(const CGGRPointF &from, const CGGRPointF &to)
    {
        (reinterpret_cast<const LineTarget &>(m_drawLine).m_function & 1 ? *(LineFunction *)(*(int *)((char *)this + reinterpret_cast<const LineTarget &>(m_drawLine).m_offset) + reinterpret_cast<const LineTarget &>(m_drawLine).m_function - 1) : (LineFunction)reinterpret_cast<const LineTarget &>(m_drawLine).m_function)((char *)this + reinterpret_cast<const LineTarget &>(m_drawLine).m_offset, from, to);
    }

    void project(CGGRPointF &point) const
    {
        point.set(m_matrix.m_x + m_matrix.m_values[0][0] * point.m_x + m_matrix.m_values[1][0] * point.m_y,
                  m_matrix.m_y + m_matrix.m_values[0][1] * point.m_x + m_matrix.m_values[1][1] * point.m_y);
    }

    static const LineDrawer s_lineDrawers[4];

    CGGRMatrix2D m_matrix;
    CGGRPointBuffer<CGGRPointF> m_points;
    LineDrawer m_drawLine;
};

class CGGR2DFramebufferBackendFixed : public CGGRFramebufferBackend {
public:
    typedef void (CGGR2DFramebufferBackendFixed::*LineDrawer)(const CGGRPoint &from, const CGGRPoint &to);

    CGGR2DFramebufferBackendFixed();
    virtual ~CGGR2DFramebufferBackendFixed();
    void beginFrame() __asm__("FUN_0932e010");
    void enable(int capability) __asm__("FUN_0932e0b0");
    void disable(int capability) __asm__("FUN_0932e040");
    void loadMatrix(const CGMatrix3 &matrix) __asm__("FUN_0932e13c");
    void multMatrix(const CGMatrix3 &matrix) __asm__("FUN_0932e204");
    void drawArrays(int mode, int first, int count) __asm__("FUN_0932e778");

private:
    void selectLineDrawer()
    {
        m_drawLine = s_lineDrawers[m_flags.isSet(8) * 2 + m_flags.isSet(16)];
    }

    typedef void (*LineFunction)(void *backend, const CGGRPoint &from, const CGGRPoint &to);
    struct LineTarget {
        int m_function;
        int m_offset;
    };
    void drawSegment(const CGGRPoint &from, const CGGRPoint &to)
    {
        (reinterpret_cast<const LineTarget &>(m_drawLine).m_function & 1 ? *(LineFunction *)(*(int *)((char *)this + reinterpret_cast<const LineTarget &>(m_drawLine).m_offset) + reinterpret_cast<const LineTarget &>(m_drawLine).m_function - 1) : (LineFunction)reinterpret_cast<const LineTarget &>(m_drawLine).m_function)((char *)this + reinterpret_cast<const LineTarget &>(m_drawLine).m_offset, from, to);
    }

    void projectFloat(CGGRPoint &point) const
    {
        int x = CGGRFixedMatrix2D::toFixed(reinterpret_cast<const CGGRPointF &>(point).m_x);
        int y = CGGRFixedMatrix2D::toFixed(reinterpret_cast<const CGGRPointF &>(point).m_y);
        long long transformedX = m_matrix.m_x;
        transformedX += (long long)m_matrix.m_a * x >> 16;
        transformedX += (long long)m_matrix.m_c * y >> 16;
        long long transformedY = m_matrix.m_y;
        transformedY += (long long)m_matrix.m_b * x >> 16;
        transformedY += (long long)m_matrix.m_d * y >> 16;
        point.set(transformedX, transformedY);
    }
    void project(CGGRPoint &point) const
    {
        long long transformedX = m_matrix.m_x;
        transformedX += (long long)m_matrix.m_a * point.m_x >> 16;
        transformedX += (long long)m_matrix.m_c * point.m_y >> 16;
        long long transformedY = m_matrix.m_y;
        transformedY += (long long)m_matrix.m_b * point.m_x >> 16;
        transformedY += (long long)m_matrix.m_d * point.m_y >> 16;
        point.set(transformedX, transformedY);
    }

    static const LineDrawer s_lineDrawers[4];

    CGGRFixedMatrix2D m_matrix;
    CGGRPointBuffer<CGGRPoint> m_points;
    LineDrawer m_drawLine;
};

template <class T> int CGGRPointBuffer<T>::reserve(int capacity)
{
    T *points = (T *)hbRealloc(m_points, capacity * sizeof(T));
    if (!points) {
        hbAssertFail(146, POINTBUFFER_FILE);
        return 0;
    }
    m_capacity = capacity;
    m_points = points;
    return 1;
}

#endif
