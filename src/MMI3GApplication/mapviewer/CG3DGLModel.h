#ifndef CG3DGLMODEL_H
#define CG3DGLMODEL_H

#include "CHBList.h"
#include "CGColor.h"

struct SGModelVector {
    SGModelVector() : m_x(0), m_y(0), m_z(0) {}
    SGModelVector(float x, float y, float z) : m_x(x), m_y(y), m_z(z) {}
    int operator==(const SGModelVector &other) const __asm__("FUN_093c7450");
    int isSame(const SGModelVector &other, float tolerance) const __asm__("FUN_093c73d4");
    SGModelVector operator+(const SGModelVector &other) const __asm__("FUN_093c746c");
    void normalize() __asm__("FUN_093c75f8");
    float x() const { return m_x; }
    float y() const { return m_y; }
    float z() const { return m_z; }

    float m_x;
    float m_y;
    float m_z;
};

struct SGGLModelVertex {
    SGModelVector m_position;
    SGModelVector m_normal;
    CGColor m_color;
};

struct SGModelColor {
    UInt8 m_red;
    UInt8 m_green;
    UInt8 m_blue;
    UInt8 m_alpha;
};

typedef CHBList<SGGLModelVertex> CGGLModelVertices;

template <> SGGLModelVertex &CHBList<SGGLModelVertex>::operator[](int index) __asm__("FUN_092a9b5c");
template <> void CHBList<SGGLModelVertex>::insert(int index, int count, const SGGLModelVertex *values) __asm__("FUN_092aa11c");
template <> void CHBList<SGGLModelVertex>::remove(int first, int last) __asm__("FUN_092a9efc");
template <> const SGGLModelVertex &CHBList<SGGLModelVertex>::operator[](int index) const __asm__("FUN_092a9bcc");

struct SGGLModelPart {
    int m_isTransparent;
    int m_hasNormals;
    int m_isUniform;
    CGGLModelVertices m_vertices;
    CGGLModelVertices m_outline;
};

inline void appendVertex(CGGLModelVertices &vertices, const SGGLModelVertex &vertex)
{
    vertices.insert(vertices.m_count, 1, &vertex);
}

inline SGGLModelVertex &lastVertex(CGGLModelVertices &vertices)
{
    return vertices[vertices.m_count - 1];
}

template <> SGModelVector &CHBList<SGModelVector>::operator[](int index) __asm__("FUN_092a007c");
template <> void CHBList<SGModelVector>::resize(int count, const SGModelVector &fill) __asm__("FUN_092a707c");
template <> void CHBList<SGModelVector>::insert(int index, int count, const SGModelVector *values) __asm__("FUN_092a749c");
template <> const SGModelVector &CHBList<SGModelVector>::operator[](int index) const __asm__("FUN_092a9d0c");
template <> const int &CHBList<int>::operator[](int index) const __asm__("FUN_080d3950");
template <> const UInt8 &CHBList<UInt8>::operator[](int index) const __asm__("FUN_08085ec0");
template <> SGGLModelPart &CHBList<SGGLModelPart>::operator[](int index) __asm__("FUN_092a9b94");

struct SGVertexBuffer {
    int m_0;
    char *m_data;
};

class CGVertexBufferManager {
public:
    int allocate(int size) __asm__("FUN_093c492c");
    void upload(int offset, int size, const void *data) __asm__("FUN_093c34a4");
    void bind(int buffer) __asm__("FUN_093c43fc");
    void unbind() __asm__("FUN_093c3458");
    char *data() const { return m_buffer->m_data; }

private:
    int m_0[7];
    SGVertexBuffer *m_buffer;
};

template <> int &CHBList<int>::operator[](int index) __asm__("FUN_08073230");
template <> void CHBList<int>::insert(int index, int count, const int *values) __asm__("FUN_0806dee8");


class CG3DGLModel {
public:
    void draw(CGVertexBufferManager *buffers, int isOutlined) __asm__("FUN_092aad38");
    void drawShadow(const SGModelVector &direction, const CGColor &color) __asm__("FUN_092ab690");
    void sortVertices(int from, int to, int *order, const CGGLModelVertices &vertices) __asm__("FUN_092a9c04");
    void updateOutlines() __asm__("FUN_092aa284");
    void removeOutline(int part, SGModelVector from, SGModelVector to) __asm__("FUN_092a9f74");
    SGModelVector groundPosition(const SGModelVector &position, const SGModelVector &direction) const __asm__("FUN_092a95b4");

    void load(const char *data, int size) __asm__("FUN_092abb48");
    void fillPart(SGGLModelPart &part, const CHBList<int> &indices, const CHBList<SGModelVector> &positions, const CHBList<SGModelVector> &normals, const CHBList<UInt8> &colors,
                  const CHBList<UInt8> &alphas, const SGModelColor &color) __asm__("FUN_092aaa00");

private:
    CHBList<SGGLModelPart> m_parts;
    CHBList<SGModelVector> m_shadow;
    CHBList<int> m_partBuffers;
    CHBList<int> m_outlineBuffers;
    CGVertexBufferManager *m_buffers;
};

#endif
