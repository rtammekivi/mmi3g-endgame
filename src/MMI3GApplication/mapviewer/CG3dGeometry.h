#ifndef CG3DGEOMETRY_H
#define CG3DGEOMETRY_H

#pragma interface

struct CG3dVertex {
    void set(float x, float y, float z)
    {
        m_x = x;
        m_y = y;
        m_z = z;
    }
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

struct CG3dDirection {
    void set(float x, float y, float z)
    {
        m_coordinates[0] = x;
        m_coordinates[1] = y;
        m_coordinates[2] = z;
    }
    void clear() { m_coordinates[0] = m_coordinates[1] = m_coordinates[2] = 0.0f; }

    float m_coordinates[3];
};

class CGLineStipple;

class CG3dPolyline {
public:
    CG3dPolyline(CG3dVertex *vertices, unsigned short amount)
    {
        m_amount = amount;
        m_start.set(0.0f, -1.0f, 0.0f);
        m_end.m_coordinates[0] = 0.0f;
        m_end.m_coordinates[1] = -1.0f;
        m_vertices = vertices;
        m_isCurved = 0;
        m_end.m_coordinates[2] = 0.0f;
    }
    void setCurve(const CG3dVertex *points, unsigned short first, unsigned short amount) __asm__("FUN_080c4a94");
    void draw(float offset, const CGLineStipple *stipple) __asm__("FUN_080c5704");

private:
    CG3dVertex *m_vertices;
    unsigned short m_amount;
    CG3dDirection m_start;
    CG3dDirection m_end;
    int m_isCurved;
};

struct CG3dPoint2 {
    void fill(float value) { m_coordinates[0] = m_coordinates[1] = value; }
    float at(int index) const __asm__("FUN_080cd56c");
    float &at(int index) __asm__("FUN_080cd5b0");

    float m_coordinates[2];
};

class CG3dBounds {
public:
    CG3dBounds();
    void clear() __asm__("FUN_080cd688");
    void extend(const CG3dPoint2 &point) __asm__("FUN_080cd5ec");

private:
    CG3dPoint2 m_minimum;
    CG3dPoint2 m_maximum;
};

#endif
