#ifndef CGCITYVISIBLESPOTS_H
#define CGCITYVISIBLESPOTS_H

#include "CHBList.h"

extern const char cityModelRendererFile[] __asm__("s_09a178e8");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

float squareRoot(float value) __asm__("FUN_08049788");

struct CGCityVector {
    CGCityVector()
    {
        for (int i = 0; i < 4; i++)
            m_values[i] = 0;
    }
    CGCityVector(float x, float y, float z, float w)
    {
        m_values[0] = x;
        m_values[1] = y;
        m_values[2] = z;
        m_values[3] = w;
    }
    CGCityVector(float x, float y, float z)
    {
        m_values[0] = x;
        m_values[1] = y;
        m_values[2] = z;
        m_values[3] = 1.0f;
    }
    CGCityVector(const CGCityVector &other)
    {
        for (int i = 0; i < 4; i++)
            (*this)[i] = other.m_values[i];
    }
    CGCityVector &operator=(const CGCityVector &other)
    {
        if (&other != this) {
            for (int i = 0; i < 4; i++)
                (*this)[i] = other.m_values[i];
        }
        return *this;
    }
    float x() const { return m_values[0]; }
    float y() const { return m_values[1]; }
    float z() const { return m_values[2]; }
    void normalize()
    {
        float length = squareRoot(m_values[0] * m_values[0] + m_values[1] * m_values[1] + m_values[2] * m_values[2]);
        for (unsigned i = 0; i < 3; i++)
            m_values[i] /= length;
        m_values[3] = 1.0f;
    }
    float &operator[](unsigned index)
    {
        if (index >= 4)
            hbAssertFailed(331, cityModelRendererFile);
        return m_values[index];
    }

    float m_values[4];
};

struct CGCitySpotPosition {
    CGCitySpotPosition();
    CGCitySpotPosition &operator=(const CGCitySpotPosition &other)
    {
        m_x = other.m_x;
        m_y = other.m_y;
        m_radius = other.m_radius;
        return *this;
    }

    int m_x;
    int m_y;
    float m_radius;
};

struct CGCitySpotHint {
    CGCitySpotHint();

    int m_name;
    int m_length;
};

struct CGCityVisibleSpot {
    CGCityVisibleSpot();
    CGCityVisibleSpot(const CGCitySpotPosition &position);
    ~CGCityVisibleSpot() {}

    CGCitySpotPosition m_position;
    CGCitySpotHint m_hint;
    float m_distance;
    CGCityVector m_direction;
    CGCityVector m_centre;
};

typedef CHBList<CGCitySpotPosition> CGCitySpotPositions;
template <> const CGCitySpotPosition &CGCitySpotPositions::operator[](int index) const;

typedef CHBList<CGCityVisibleSpot> CGCityVisibleSpots;
template <> CGCityVisibleSpot &CGCityVisibleSpots::operator[](int index);
template <> const CGCityVisibleSpot &CGCityVisibleSpots::operator[](int index) const;
#ifndef CGCITYVISIBLESPOTS_RESERVE
template <> void CGCityVisibleSpots::reserve(int capacity);
#endif
template <> CGCityVisibleSpots::CHBList();
template <> CGCityVisibleSpots::~CHBList();

#endif
