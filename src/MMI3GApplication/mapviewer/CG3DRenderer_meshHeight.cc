/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CG3DRenderer.h"

double magnitude(double value) __asm__("FUN_08048d78");

int CG3DRenderer::heightAt(float &height, SGGlobeVector position, const SG3DHeightVertex *vertices, int count) const
{
    if (int isValid = vertices && count > 0) {
        float smallest = 1e-7f;
        double x = position.x();
        double y = position.y();
        for (int i = 0; i < count - 2; i++) {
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
                    height = first * vertices[i].m_z + second * vertices[i + 1].m_z + third * vertices[i + 2].m_z;
                    return 1;
                }
            }
        }
    }
    return 0;
}
