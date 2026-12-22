/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CG3dGeometry.h"

void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const char s_file[] __asm__("s_093e1c08");

void CG3dPolyline::setCurve(const CG3dVertex *points, unsigned short first, unsigned short amount)
{
    m_isCurved = 1;
    if (amount <= 1)
        hbAssertFailed(255, s_file);
    if ((points != 0 && amount > 1) != 0 && m_vertices) {
        const float step = 1.0f / (amount - 1);
        float t = 0.0f;
        CG3dVertex *vertices = &m_vertices[first];
        for (unsigned short i = 0; i < amount; i++) {
            const int index = i;
            const float s = 1.0f - t;
            vertices[index].m_coordinates[0] = points[0].m_coordinates[0] * s * s + 2 * points[1].m_coordinates[0] * s * t + points[2].m_coordinates[0] * t * t;
            vertices[index].m_coordinates[1] = points[0].m_coordinates[1] * s * s + 2 * points[1].m_coordinates[1] * s * t + points[2].m_coordinates[1] * t * t;
            vertices[index].m_coordinates[2] = points[0].m_coordinates[2] * s * s + 2 * points[1].m_coordinates[2] * s * t + points[2].m_coordinates[2] * t * t;
            t += step;
        }
    }
}
