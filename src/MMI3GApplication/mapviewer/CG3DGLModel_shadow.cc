/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 glVertexPointer=0x0804b5b8 glDrawArrays=0x08049e50 glEnable=0x0804c1f8 glDisable=0x08049ff4 */
#include "CG3DGLModel.h"

extern "C" {
void glEnable(unsigned capability);
void glDisable(unsigned capability);
void glVertexPointer(int size, unsigned type, int stride, const void *pointer);
void glDrawArrays(unsigned mode, int first, int count);
}

enum { GL_TRIANGLES = 4, GL_BLEND = 0x0be2, GL_FLOAT = 0x1406 };

void CG3DGLModel::drawShadow(const SGModelVector &direction, const CGColor &color)
{
    m_shadow.resize(0, SGModelVector());
    for (int i = 0; i < m_parts.m_count; i++) {
        if (!m_parts[i].m_isTransparent) {
            for (int j = 0; j < m_parts[i].m_vertices.m_count; j += 3) {
                if (m_parts[i].m_vertices[j].m_position.m_z > 0 || m_parts[i].m_vertices[j + 1].m_position.m_z > 0
                    || m_parts[i].m_vertices[j + 2].m_position.m_z > 0) {
                    m_shadow.insert(m_shadow.count(), 1, &groundPosition(m_parts[i].m_vertices[j].m_position, direction));
                    m_shadow.insert(m_shadow.count(), 1, &groundPosition(m_parts[i].m_vertices[j + 1].m_position, direction));
                    m_shadow.insert(m_shadow.count(), 1, &groundPosition(m_parts[i].m_vertices[j + 2].m_position, direction));
                }
            }
        }
    }
    if (m_shadow.count() > 0) {
        color.select();
        if (color.m_alpha != 255)
            glEnable(GL_BLEND);
        glVertexPointer(3, GL_FLOAT, 0, &m_shadow[0]);
        glDrawArrays(GL_TRIANGLES, 0, m_shadow.count());
        glDisable(GL_BLEND);
    }
}

void CG3DGLModel::removeOutline(int part, SGModelVector from, SGModelVector to)
{
    if (m_parts.m_count > 1) {
        for (int i = 0; i < part; i++) {
            for (int j = 0; j < m_parts[i].m_outline.m_count; j += 2) {
                if (m_parts[i].m_outline[j].m_position == from && m_parts[i].m_outline[j + 1].m_position == to) {
                    m_parts[i].m_outline.remove(j, j);
                    m_parts[i].m_outline.remove(j, j);
                    return;
                }
                if (m_parts[i].m_outline[j].m_position == to && m_parts[i].m_outline[j + 1].m_position == from) {
                    m_parts[i].m_outline.remove(j, j);
                    m_parts[i].m_outline.remove(j, j);
                    return;
                }
            }
        }
    }
}
