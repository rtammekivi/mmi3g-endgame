/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _Znaj=0x0807e760 _ZN11CGMeshIndexC1ERK14CGMeshPositioni=0x09352406 _ZN16CGMeshIndexCacheC1ERK14CGMeshPositioni=0x09353534 _ZN7CHBListI11CGMeshIndexEC1Ev=0x092fa520 _ZN7CHBListI11CGMeshIndexEixEi=0x092f9658 _ZNK7CHBListI11CGMeshIndexEixEi=0x092fa7c4 _ZN7CHBListI11CGMeshIndexE6resizeEiRKS0_=0x09300868 __sdivsi3_i4=0x08048e3c __fpscr_values=0x09a61230 _ZdaPv=0x0807e79c _ZN11CGMeshIndexC1Ev=0x093523f0 */
#define CHBLIST_CTOR_OUT_OF_LINE
#include "CGRegularMesh.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

extern const char s_CGRegularMesh_cpp[] __asm__("s_09a146d0");
extern const CGMeshIndex invalidMeshIndex __asm__("d_09d8ada0");

extern template class CHBList<CGMeshIndex>;

CGMeshIndex::CGMeshIndex(const CGMeshPosition &position, int level)
    : CGMeshPosition(position), m_level(level)
{
}

void CGMeshIndex::raiseToLevel(int level)
{
    while (m_level > level) {
        m_x /= 2;
        m_y /= 2;
        m_level--;
    }
}

bool CGMeshIndex::operator<(const CGMeshIndex &other) const
{
    if (m_level < other.m_level)
        return true;
    if (m_level > other.m_level)
        return false;
    if (m_y < other.m_y)
        return true;
    if (m_y > other.m_y)
        return false;
    if (m_x < other.m_x)
        return true;
    return false;
}

int CGMeshIndex::isValid() const
{
    int isValid = 0;
    if (m_level >= 0 && m_x >= 0 && m_y >= 0) {
        int count = 1 << m_level;
        if (m_x < count && m_y < count)
            isValid = 1;
    }
    return isValid;
}

void CGRegularMesh::markLeftOf(float limit, CGMeshVertex *vertices, int count)
{
    if (!vertices) {
        hbAssertFailed(163, s_CGRegularMesh_cpp);
        return;
    }
    for (int i = 0; i < count; i++) {
        if (vertices[i].m_x < limit) {
            vertices[i].m_color[0] = 0.0f;
            vertices[i].m_color[1] = 0.0f;
            vertices[i].m_color[2] = 1.0f;
        }
    }
}

void CGRegularMesh::markRightOf(float limit, CGMeshVertex *vertices, int count)
{
    if (!vertices) {
        hbAssertFailed(183, s_CGRegularMesh_cpp);
        return;
    }
    for (int i = 0; i < count; i++) {
        if (vertices[i].m_x > limit) {
            vertices[i].m_color[0] = 0.0f;
            vertices[i].m_color[1] = 0.0f;
            vertices[i].m_color[2] = 1.0f;
        }
    }
}

void CGRegularMesh::markAbove(float limit, CGMeshVertex *vertices, int count)
{
    if (!vertices) {
        hbAssertFailed(202, s_CGRegularMesh_cpp);
        return;
    }
    for (int i = 0; i < count; i++) {
        if (vertices[i].m_y < limit) {
            vertices[i].m_color[0] = 0.0f;
            vertices[i].m_color[1] = 0.0f;
            vertices[i].m_color[2] = 1.0f;
        }
    }
}

void CGRegularMesh::markBelow(float limit, CGMeshVertex *vertices, int count)
{
    if (!vertices) {
        hbAssertFailed(222, s_CGRegularMesh_cpp);
        return;
    }
    for (int i = 0; i < count; i++) {
        if (vertices[i].m_y > limit) {
            vertices[i].m_color[0] = 0.0f;
            vertices[i].m_color[1] = 0.0f;
            vertices[i].m_color[2] = 1.0f;
        }
    }
}

CGMeshIndexCache::CGMeshIndexCache(const CGMeshPosition &size, int cellSize)
    : m_size(size), m_cellSize(cellSize), m_heights(new float[size.m_x * size.m_y]), m_columnMask(size.m_x - 1),
      m_rowMask(size.m_y - 1), m_scale(1.0f)
{
    m_indices.resize(size.m_x / cellSize * size.m_y / cellSize, invalidMeshIndex);
}

int CGMeshIndexCache::contains(const CGMeshIndex &index) const
{
    return index == m_indices[positionOf(index)];
}

void CGMeshIndexCache::remove(const CGMeshIndex &index)
{
    m_indices[positionOf(index)] = invalidMeshIndex;
}

void CGMeshIndexCache::insert(const CGMeshIndex &index)
{
    m_indices[positionOf(index)] = index;
}
