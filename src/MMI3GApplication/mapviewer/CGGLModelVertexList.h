#ifndef CGGLMODELVERTEXLIST_H
#define CGGLMODELVERTEXLIST_H

#include "CHBList.h"

struct SGGLModelVector {
    SGGLModelVector() : m_x(0), m_y(0), m_z(0) {}

    float m_x;
    float m_y;
    float m_z;
};

class CGGLModelColor {
public:
    CGGLModelColor();

private:
    unsigned m_value;
};

struct SGGLModelVertex {
    SGGLModelVector m_position;
    SGGLModelVector m_normal;
    CGGLModelColor m_color;
};

class CGGLModelVertexList : public CHBList<SGGLModelVertex> {
public:
    CGGLModelVertexList();
    ~CGGLModelVertexList();
    CGGLModelVertexList &operator=(const CGGLModelVertexList &other) __asm__("FUN_092ab8c8");
};

#endif
