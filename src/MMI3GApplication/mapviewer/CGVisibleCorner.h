#ifndef CGVISIBLECORNER_H
#define CGVISIBLECORNER_H

#include "CGFaceRenderer.h"
#include "CGGlobeRenderer.h"

extern "C" double sqrt(double value) __asm__("FUN_08048dcc");

template <> void CHBList<SGVisibleCorner>::resize(int count, const SGVisibleCorner &fill);
template <> void CHBList<SGVisibleCorner>::reserve(int count);
template <> void CHBList<SGVisibleCorner>::insert(int index, int count, const SGVisibleCorner *values);
template <> SGVisibleCorner &CHBList<SGVisibleCorner>::operator[](int index);

struct SGPolygonVector {
    SGPolygonVector() : m_x(0), m_y(0) {}
    ~SGPolygonVector() {}
    float x() const { return m_x; }
    float y() const { return m_y; }

    float m_x;
    float m_y;
};

static inline void append(CHBList<SGVisibleCorner> &corners, const SGVisibleCorner &corner)
{
    corners.insert(corners.m_count, 1, &corner);
}

static inline CScreenPoint rounded(const SGPolygonVector &position)
{
    return CScreenPoint((int)(position.x() + 0.5f), (int)(position.y() + 0.5f));
}

#endif
