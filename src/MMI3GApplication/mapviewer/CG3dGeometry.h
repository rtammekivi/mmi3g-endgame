#ifndef CG3DGEOMETRY_H
#define CG3DGEOMETRY_H

#pragma interface

struct CG3dVertex {
    CG3dVertex &operator=(const CG3dVertex &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        m_z = other.m_z;
        return *this;
    }

    float m_x;
    float m_y;
    float m_z;
};

class CG3dDirection {
public:
    CG3dDirection() {}
    CG3dDirection(float x, float y, float z)
    {
        m_coordinates[0] = x;
        m_coordinates[1] = y;
        m_coordinates[2] = z;
    }
    void clear() { m_coordinates[0] = m_coordinates[1] = m_coordinates[2] = 0.0f; }

private:
    float m_coordinates[3];
};

class CGLineStipple;

class CG3dPolyline {
public:
    CG3dPolyline(CG3dVertex *vertices, unsigned short amount)
        : m_vertices(vertices), m_amount(amount), m_start(0.0f, -1.0f, 0.0f), m_end(0.0f, -1.0f, 0.0f), m_isOpen(0)
    {
    }
    void setCurve(const CG3dVertex *points, unsigned short first, unsigned amount) __asm__("FUN_080c4a94");
    void draw(CGLineStipple *stipple, float offset) __asm__("FUN_080c5704");
    void drawParallel(const float *width, CGLineStipple *inner, unsigned short innerAmount, CGLineStipple *border,
                      int isFilled) __asm__("FUN_080c5734");

private:
    CG3dVertex *m_vertices;
    unsigned short m_amount;
    CG3dDirection m_start;
    CG3dDirection m_end;
    int m_isOpen;
};

class CG3dBounds {
public:
    CG3dBounds() __asm__("FUN_080cd118");
    void extend(const CG3dVertex &vertex) __asm__("FUN_080cd5ec");

private:
    float m_minX;
    float m_minY;
    float m_maxX;
    float m_maxY;
};

#endif
