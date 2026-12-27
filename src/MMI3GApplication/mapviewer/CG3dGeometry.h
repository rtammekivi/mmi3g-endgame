#ifndef CG3DGEOMETRY_H
#define CG3DGEOMETRY_H

#pragma interface

struct CG3dVertex {
    void set(float x, float y, float z)
    {
        m_coordinates[0] = x;
        m_coordinates[1] = y;
        m_coordinates[2] = z;
    }
    void clear() { m_coordinates[0] = m_coordinates[1] = m_coordinates[2] = 0.0f; }
    CG3dVertex &operator=(const CG3dVertex &other)
    {
        m_coordinates[0] = other.m_coordinates[0];
        m_coordinates[1] = other.m_coordinates[1];
        m_coordinates[2] = other.m_coordinates[2];
        return *this;
    }

    float m_coordinates[3];
};

class CGLineStipple;

class CG3dPolyline {
public:
    CG3dPolyline(CG3dVertex *vertices, unsigned short amount)
    {
        m_vertices = vertices;
        m_amount = amount;
        m_isCurved = 0;
        m_directions[0] = 0.0f;
        m_directions[1] = -1.0f;
        m_directions[2] = 0.0f;
        m_directions[3] = 0.0f;
        m_directions[4] = -1.0f;
        m_directions[5] = 0.0f;
    }
    void setCurve(const CG3dVertex *points, unsigned short first, unsigned short amount) __asm__("FUN_080c4a94");
    void setCurves(const CG3dVertex *points, unsigned short amount) __asm__("FUN_080c4bac");
    float direction(int index) const { return m_directions[index]; }
    unsigned short amount() const { return m_amount; }
    CG3dVertex *vertices() { return m_vertices; }
    CG3dVertex *vertex(unsigned short index) { return &m_vertices[index]; }
    const CG3dVertex *vertices() const { return m_vertices; }
    void setAmount(unsigned short amount) { m_amount = amount; }
    void removeLast() { m_amount--; }
    void addLast() { m_amount++; }
    void setCurved(int isCurved) { m_isCurved = isCurved; }
    void setVertex(unsigned short index, const CG3dVertex *vertex)
    {
        if ((index < m_amount && vertex) != 0)
            m_vertices[index] = *vertex;
    }
    int isCurved() const { return m_isCurved; }
    void getVertex(unsigned short index, CG3dVertex *vertex) const
    {
        if ((index < m_amount && vertex) != 0)
            *vertex = m_vertices[index];
    }
    void draw(float offset, const CGLineStipple *stipple) __asm__("FUN_080c5704");

private:
    CG3dVertex *m_vertices;
    unsigned short m_amount;
    float m_directions[6];
    int m_isCurved;
};

struct CG3dPoint2 {
    CG3dPoint2() {}
    CG3dPoint2(const CG3dPoint2 &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
    }
    void set(float x, float y)
    {
        m_x = x;
        m_y = y;
    }
    void fill(float value) { m_x = m_y = value; }
    float at(int index) const __asm__("FUN_080cd56c");
    float &at(int index) __asm__("FUN_080cd5b0");

    float m_x;
    float m_y;
};

class CG3dBounds {
public:
    CG3dBounds();
    void clear() __asm__("FUN_080cd688");
    void extend(const CG3dPoint2 &point) __asm__("FUN_080cd5ec");
    float left() const { return m_minimum.m_x; }
    float top() const { return m_minimum.m_y; }
    float right() const { return m_maximum.m_x; }
    float bottom() const { return m_maximum.m_y; }
    int intersects(CG3dBounds other) const
    {
        if (other.left() > right() || other.top() > bottom() || left() > other.right() || top() > other.bottom())
            return 0;
        return 1;
    }

private:
    CG3dPoint2 m_minimum;
    CG3dPoint2 m_maximum;
};

#endif
