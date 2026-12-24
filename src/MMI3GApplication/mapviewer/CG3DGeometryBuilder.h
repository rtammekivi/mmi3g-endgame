#ifndef CG3DGEOMETRYBUILDER_H
#define CG3DGEOMETRYBUILDER_H

#pragma interface

struct CG3DTexturePoint {
    CG3DTexturePoint(float u, float v) : m_u(u), m_v(v) {}
    CG3DTexturePoint(const CG3DTexturePoint &other) : m_u(other.m_u), m_v(other.m_v) {}
    float u() const { return m_u; }
    float v() const { return m_v; }

    float m_u;
    float m_v;
};

struct CG3DPlanePoint {
    float x() const { return m_x; }
    float y() const { return m_y; }

    float m_x;
    float m_y;
};

struct CG3DSpacePoint {
    CG3DSpacePoint(float x, float y, float z) : m_x(x), m_y(y), m_z(z) {}
    float x() const { return m_x; }
    float y() const { return m_y; }
    float z() const { return m_z; }

    float m_x;
    float m_y;
    float m_z;
};

class CG3DVertexNode {
public:
    CG3DVertexNode();
    virtual ~CG3DVertexNode();
    CG3DVertexNode *next() const __asm__("FUN_093c5b8c");
    void setNext(CG3DVertexNode *next) __asm__("FUN_093c5c98");

private:
    CG3DVertexNode *m_next;
};

class CG3DGeometryVertex : public CG3DVertexNode {
public:
    CG3DGeometryVertex(const CG3DSpacePoint &position, const CG3DTexturePoint &texture);
    virtual ~CG3DGeometryVertex();
    const CG3DSpacePoint &position() const __asm__("FUN_093c5a94");
    const CG3DTexturePoint &texture() const __asm__("FUN_093c5aa6");
    CG3DGeometryVertex *nextVertex() const { return static_cast<CG3DGeometryVertex *>(next()); }

private:
    CG3DSpacePoint m_position;
    CG3DTexturePoint m_texture;
};

class CG3DPrimitiveNode {
public:
    CG3DPrimitiveNode();
    virtual ~CG3DPrimitiveNode();

protected:
    CG3DPrimitiveNode *m_next;
};

class CG3DGeometryPrimitive : public CG3DPrimitiveNode {
public:
    CG3DGeometryPrimitive(int mode);
    virtual ~CG3DGeometryPrimitive();
    CG3DGeometryPrimitive *next() const __asm__("FUN_093c58d0");
    CG3DGeometryVertex *firstVertex() const __asm__("FUN_093c5d88");
    int mode() const __asm__("FUN_093c5d98");
    int amount() const __asm__("FUN_093c59a4");
    int texture() const __asm__("FUN_093c5994");
    void append(CG3DGeometryVertex *vertex) __asm__("FUN_093c5ca8");

private:
    int m_mode;
    CG3DGeometryVertex *m_first;
    CG3DGeometryVertex *m_last;
    int m_amount;
    int m_texture;
    CG3DTexturePoint m_texturePoint;
};

class CG3DGeometryBuilder {
public:
    CG3DGeometryBuilder();
    virtual ~CG3DGeometryBuilder();
    void clear() __asm__("FUN_093c58e0");
    int texturedAmount() const __asm__("FUN_093c59b4");
    int amount() const __asm__("FUN_093c5a00");
    void addVertex(const CG3DSpacePoint &position) __asm__("FUN_093c5ce0");
    void addVertex(const CG3DPlanePoint &position) __asm__("FUN_093c5d54");

protected:
    CG3DGeometryPrimitive *m_first;
    CG3DGeometryPrimitive *m_last;
    int m_amount;
};

class CG3DPrimitiveRange {
public:
    CG3DPrimitiveRange();
    void set(int mode, int amount, int texture) __asm__("FUN_093c5e68");
    int texture() const __asm__("FUN_093c5e7c");
    int amount() const __asm__("FUN_093c5e8c");
    void draw(int &first) const __asm__("FUN_093c6100");

private:
    int m_mode;
    int m_amount;
    int m_texture;
};

class CG3DGeometry : public CG3DGeometryBuilder {
public:
    CG3DGeometry();
    virtual ~CG3DGeometry();
    void release() __asm__("FUN_093c5eb0");
    void compile() __asm__("FUN_093c5efc");
    void draw() const __asm__("FUN_093c6130");

private:
    float *m_positions;
    CG3DPrimitiveRange *m_ranges;
    float *m_textures;
    int m_rangeAmount;
};

#endif
