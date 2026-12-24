/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer -fcheck-new -fno-implicit-templates -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZdlPv=0x0807e414 __movstrSI12_i4=0x0804d180 _ZN14CG3DVertexNodeC2Ev=0x093c5a10 _ZN18CG3DGeometryVertexC1ERK14CG3DSpacePointRK16CG3DTexturePoint=0x093c5a48 _ZTV18CG3DGeometryVertex=0x09a27620 _ZN17CG3DPrimitiveNodeC2Ev=0x093c5ab8 _ZN17CG3DPrimitiveNodeD2Ev=0x093c5ad4 _ZTV21CG3DGeometryPrimitive=0x09a27600 _ZN21CG3DGeometryPrimitiveC1Ei=0x093c5af0 _ZN21CG3DGeometryPrimitiveD1Ev=0x093c5be8 _ZN21CG3DGeometryPrimitiveD0Ev=0x093c5c3c _ZN18CG3DPrimitiveRangeC1Ev=0x093c5e50 glVertexPointer=0x0804b5b8 glTexCoordPointer=0x08048c44 glEnableClientState=0x080499d4 glDisableClientState=0x0804c658 glEnable=0x0804c1f8 glDisable=0x08049ff4 */
#include "CG3DGeometryBuilder.h"

enum {
    GL_TEXTURE_2D = 0xde1,
    GL_FLOAT = 0x1406,
    GL_TEXTURE_COORD_ARRAY = 0x8078
};

extern "C" {
void glVertexPointer(int size, unsigned type, int stride, const void *data);
void glTexCoordPointer(int size, unsigned type, int stride, const void *data);
void glEnableClientState(unsigned array);
void glDisableClientState(unsigned array);
void glEnable(unsigned capability);
void glDisable(unsigned capability);
}

void CG3DGeometryBuilder::clear()
{
    CG3DGeometryPrimitive *primitive = m_first;
    while (primitive) {
        CG3DGeometryPrimitive *next = primitive->next();
        delete primitive;
        primitive = next;
    }
    m_first = 0;
    m_last = 0;
    m_amount = 0;
}

int CG3DGeometryBuilder::texturedAmount() const
{
    int amount = 0;
    for (CG3DGeometryPrimitive *primitive = m_first; primitive; primitive = primitive->next()) {
        if (primitive->texture())
            amount += primitive->amount();
    }
    return amount;
}

CG3DGeometryVertex::CG3DGeometryVertex(const CG3DSpacePoint &position, const CG3DTexturePoint &texture) : m_position(position), m_texture(texture)
{
}

CG3DGeometryPrimitive::CG3DGeometryPrimitive(int mode) : m_mode(mode), m_first(0), m_last(0), m_amount(0), m_texture(0), m_texturePoint(0, 0)
{
}

CG3DGeometryPrimitive::~CG3DGeometryPrimitive()
{
    CG3DGeometryVertex *vertex = m_first;
    while (vertex) {
        CG3DGeometryVertex *next = vertex->nextVertex();
        delete vertex;
        vertex = next;
    }
}

void CG3DGeometryPrimitive::append(CG3DGeometryVertex *vertex)
{
    if (m_last) {
        m_last->setNext(vertex);
        m_last = vertex;
    } else {
        m_first = vertex;
        m_last = vertex;
    }
    m_amount++;
}

void CG3DGeometryBuilder::addVertex(const CG3DPlanePoint &position)
{
    addVertex(CG3DSpacePoint(position.x(), position.y(), 0));
}

void CG3DGeometry::compile()
{
    release();
    float *position = new float[amount() * 3];
    m_positions = position;
    int rangeAmount = 0;
    for (CG3DGeometryPrimitive *primitive = m_first; primitive; primitive = primitive->next()) {
        for (CG3DGeometryVertex *vertex = primitive->firstVertex(); vertex; vertex = vertex->nextVertex()) {
            const CG3DSpacePoint &point = vertex->position();
            *position++ = point.x();
            *position++ = point.y();
            *position++ = point.z();
        }
        rangeAmount++;
    }
    int texturedVertices = texturedAmount();
    if (texturedVertices > 0) {
        m_textures = new float[texturedVertices * 2];
        float *texture = m_textures;
        for (CG3DGeometryPrimitive *primitive = m_first; primitive; primitive = primitive->next()) {
            if (primitive->texture()) {
                for (CG3DGeometryVertex *vertex = primitive->firstVertex(); vertex; vertex = vertex->nextVertex()) {
                    const CG3DTexturePoint &point = vertex->texture();
                    *texture++ = point.u();
                    *texture++ = point.v();
                }
            }
        }
    }
    m_rangeAmount = rangeAmount;
    m_ranges = new CG3DPrimitiveRange[rangeAmount];
    int index = 0;
    for (CG3DGeometryPrimitive *primitive = m_first; primitive; primitive = primitive->next()) {
        m_ranges[index].set(primitive->mode(), primitive->amount(), primitive->texture());
        index++;
    }
    clear();
}

void CG3DGeometry::draw() const
{
    if (!m_positions)
        return;
    const float *position = m_positions;
    const float *texture = m_textures;
    int lastTexture = 0;
    int first = 0;
    const CG3DPrimitiveRange *range = m_ranges;
    if (!range)
        return;
    for (int i = 0; i < m_rangeAmount; i++) {
        int rangeTexture = range->texture();
        int isChanged = i == 0 || rangeTexture != lastTexture;
        if (isChanged) {
            lastTexture = rangeTexture;
            glVertexPointer(3, GL_FLOAT, 0, position);
            first = 0;
            if (rangeTexture) {
                glTexCoordPointer(2, GL_FLOAT, 0, texture);
                glEnableClientState(GL_TEXTURE_COORD_ARRAY);
                glEnable(GL_TEXTURE_2D);
            } else {
                glDisableClientState(GL_TEXTURE_COORD_ARRAY);
                glDisable(GL_TEXTURE_2D);
            }
        }
        range->draw(first);
        int amount = range->amount();
        position += amount;
        if (rangeTexture) {
            if (texture)
                texture += amount;
        }
        range++;
    }
    if (lastTexture) {
        glDisableClientState(GL_TEXTURE_COORD_ARRAY);
        glDisable(GL_TEXTURE_2D);
    }
}
