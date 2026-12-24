/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CGGlobeRenderer.h"

double magnitude(double value) __asm__("FUN_08048d78");

struct SGGlobeMeshVertex {
    int m_0[5];
    float m_x;
    float m_y;
    float m_z;
};

int CGGlobeRenderer::heightAt(float &height, SGGlobeVector position, const SGGlobeTile &tile) const
{
    if (tile.m_level == m_level && tile.m_state <= 1 && tile.m_position.x() <= position.x() && tile.m_position.y() <= position.y()
        && tile.m_position.x() + m_tileWidth >= position.x() && tile.m_position.y() + m_tileHeight >= position.y() && tile.m_vertexCount != -1) {
        float smallest = 1e-7f;
        double x = position.x();
        double y = position.y();
        for (int i = 0; i < tile.m_vertexCount - 2; i++) {
            const SGGlobeMeshVertex *vertices = (const SGGlobeMeshVertex *)tile.m_vertices;
            double x0 = vertices[i].m_x;
            double y0 = vertices[i].m_y;
            double x1 = vertices[i + 1].m_x;
            double y1 = vertices[i + 1].m_y;
            double x2 = vertices[i + 2].m_x;
            double y2 = vertices[i + 2].m_y;
            double area = x0 * y1 + x1 * y2 + x2 * y0 - x0 * y2 - x1 * y0 - x2 * y1;
            if (!(magnitude(area) < smallest)) {
                double firstArea = x * y1 + x1 * y2 + x2 * y - x * y2 - x1 * y - x2 * y1;
                double secondArea = x0 * y + x * y2 + x2 * y0 - x0 * y2 - x * y0 - x2 * y;
                double thirdArea = x0 * y1 + x1 * y + x * y0 - x0 * y - x1 * y0 - x * y1;
                float first = firstArea / area;
                float second = secondArea / area;
                float third = thirdArea / area;
                if (first >= 0 && second >= 0 && third >= 0) {
                    const SGGlobeMeshVertex *corners = (const SGGlobeMeshVertex *)tile.m_vertices;
                    height = first * corners[i].m_z + second * corners[i + 1].m_z + third * corners[i + 2].m_z;
                    return 1;
                }
            }
        }
    }
    return 0;
}
