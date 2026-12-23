/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZGVZ9binaryLogdE4base=0x09d89aa8 _ZZ9binaryLogdE4base=0x09d89cf0 */
#include "CGGlobeRenderer.h"

double computeLog(double value, int isDecimal) __asm__("FUN_0804b858");

static inline double log(double value)
{
    return computeLog(value, 0);
}

static inline double binaryLog(double value)
{
    static double base = log(2.0);
    return log(value) / base;
}

int CGGlobeRenderer::levelFor(double scale) const
{
    enum { MapWidth = 25920000 };
    double width = m_heightArea.width() / scale;
    if (m_projection) {
        float viewHeight = m_viewHeight;
        if (viewHeight < 2 * m_projection->height()) {
            viewHeight = m_viewHeight;
            width *= viewHeight / (2 * m_projection->height());
        }
    }
    double value = binaryLog(width);
    double level;
    if (value > 0)
        level = value + 0.5;
    else
        level = value - 0.5;
    int lowest = -(int)(binaryLog(MapWidth / (double)(m_heightArea.width() * 8.0f)) + 0.5);
    if (lowest > level)
        level = lowest;
    return (int)level;
}
