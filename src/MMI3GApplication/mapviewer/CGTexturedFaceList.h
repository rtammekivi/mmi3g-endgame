#ifndef CGTEXTUREDFACELIST_H
#define CGTEXTUREDFACELIST_H

#include "CGGlobeRenderer.h"
#include "CGFaceRenderer.h"

template <> CGTexturedFace *&CHBList<CGTexturedFace *>::operator[](int index);

typedef CHBList<CGTexturedFace *> CGTexturedFaceList;

class CGFaceOrder {
public:
    explicit CGFaceOrder(const SGGlobeVector &direction);
    CGFaceOrder(const CGFaceOrder &other);

private:
    float m_x;
    float m_y;
};

void sortFaces(CGTexturedFaceList &faces, const CGFaceOrder &order) __asm__("FUN_092fb988");
static inline CGTexturedFaceList &faces(const SGGlobeContext &context)
{
    return reinterpret_cast<CGTexturedFaceList &>(*context.m_images);
}

static inline double radians(double degrees)
{
    return degrees * 3.14159265358979323846 / 180;
}

#endif
