/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
#include "CGGRLine.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");

enum {
    GL_SHORT = 0x1402
};

extern const char fileCGGRPrimitive[] __asm__("s_09a0a3c4");

void CGGRPolygon::drawOutline(SGGRDrawContext *context, const CGColor &fill, const CGColor &border, const CGColor &shadow,
                              const CGGROffset &offset) const
{
    context->m_graphics->setVertexPointer(2, GL_SHORT, sizeof(SGGRShortPoint), m_points);
    SGGROutline outline(context->m_indices);
    switch (m_type) {
    case TriangleStrip: {
        int isOdd = m_count & 1;
        addOutlinePoint(context, 0, isEdge(m_points), outline, fill, border, shadow, offset);
        if (isOdd) {
            for (unsigned i = 1; i <= m_count - 2; i += 2)
                addOutlinePoint(context, i, isEdge(m_points + i + 1), outline, fill, border, shadow, offset);
            for (unsigned i = m_count - 1; i > 1; i -= 2)
                addOutlinePoint(context, i, isEdge(m_points + i - 1), outline, fill, border, shadow, offset);
        } else {
            for (unsigned i = 1; i <= m_count - 3; i += 2)
                addOutlinePoint(context, i, isEdge(m_points + i + 1), outline, fill, border, shadow, offset);
            addOutlinePoint(context, m_count - 1, isEdge(m_points + m_count - 1), outline, fill, border, shadow, offset);
            for (unsigned i = m_count - 2; i > 1; i -= 2)
                addOutlinePoint(context, i, isEdge(m_points + i - 1), outline, fill, border, shadow, offset);
        }
        addOutlinePoint(context, 0, 1, outline, fill, border, shadow, offset);
        break;
    }
    case Triangles:
        if (m_count % 3 != 0)
            hbAssertFailed(235, fileCGGRPrimitive);
        for (unsigned i = 0; i < m_count; i += 3) {
            addOutlinePoint(context, i, isEdge(m_points + i), outline, fill, border, shadow, offset);
            i++;
            addOutlinePoint(context, i, isEdge(m_points + i), outline, fill, border, shadow, offset);
            i++;
            addOutlinePoint(context, i, isEdge(m_points + i), outline, fill, border, shadow, offset);
            i -= 2;
            addOutlinePoint(context, i, 1, outline, fill, border, shadow, offset);
        }
        break;
    case TriangleFan:
        for (unsigned i = 0; i < m_count; i++)
            addOutlinePoint(context, i, isEdge(m_points + i), outline, fill, border, shadow, offset);
        addOutlinePoint(context, 0, 1, outline, fill, border, shadow, offset);
        break;
    }
}
