/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZGVZ9binaryLogdE4base=0x09d89aa8 _ZZ9binaryLogdE4base=0x09d89cf0 */
#include "CG3DRenderer.h"

double computeLog(double value, int isDecimal) __asm__("FUN_0804b858");
extern "C" double sqrt(double value) __asm__("FUN_08048dcc");
extern "C" double tan(double angle) __asm__("FUN_0804bd44");
extern "C" double modf(double value, double *whole) __asm__("FUN_0804ab00");

extern const CHBTraceInfo traceCG3DRendererGetLevelInContainer __asm__("d_09d8a034");
extern const char textViewportSize[] __asm__("s_09a0a830");
extern const char textTextureStripes[] __asm__("s_09a0a850");

static inline double log(double value)
{
    return computeLog(value, 0);
}

static inline double binaryLog(double value)
{
    static double base = log(2.0);
    return log(value) / base;
}

int CG3DRenderer::levelFor(const CG3DCamera &camera)
{
    enum { FewStripes = 8, ManyStripes = 12 };

    int level;
    {
        CHBTrace trace(&traceCG3DRendererGetLevelInContainer);
        const double *matrix = camera.viewMatrix();
        double scale = sqrt(matrix[0] * matrix[0] + matrix[3] * matrix[3]);
        float width = camera.window().size().m_x;
        float height = camera.window().size().m_y;
        float angle = camera.angle();
        float distance = height / (2 * tan(angle / 114.59155902616465));
        double size = camera.visibleLength();
        if (size < 0) {
            double extent = 2 * (width * 0.5f) * (camera.height() + distance) / distance;
            double half = 0.5 * extent;
            double diagonal = sqrt(half * half + (camera.height() + distance) * (camera.height() + distance));
            size = extent;
            if (diagonal > size)
                size = diagonal;
            trace.info(textViewportSize, size);
        }
        double range = size / scale;
        double whole;
        double length = range / (m_grid.rows() - 1);
        double rest = modf(binaryLog(m_heightArea.height() / length), &whole);
        int part = (int)whole;
        level = part;
        if (rest < 0) {
            level = part - 1;
            rest += 1.0;
        }
        int rows = 11;
        int columns = 17;
        if (m_stripeCount != 1)
            columns = 16;
        if (m_grid.rows() == 11) {
            rows = 8;
            columns = 12;
        }
        double otherWhole;
        double otherLength = range / (rows - 1);
        double otherRest = modf(binaryLog(m_heightArea.height() / otherLength), &otherWhole);
        int otherPart = (int)otherWhole;
        int otherLevel = otherPart;
        if (otherRest < 0) {
            otherLevel = otherPart - 1;
            otherRest += 1.0;
        }
        if (rest > otherRest) {
            m_grid.set(columns, rows);
            SGGlobePosition &stripe = m_stripeSize;
            stripe.m_x = (double)m_textureLength / m_grid.columns();
            double textureLength = m_textureLength;
            stripe.m_y = textureLength / m_grid.rows();
            resetTiles();
            level = otherLevel;
        }
        if (m_stripeCount == ManyStripes && m_grid.columns() == 16)
            m_stripeCount = FewStripes;
        if (m_stripeCount == FewStripes && m_grid.columns() == 12)
            m_stripeCount = ManyStripes;
        trace.info(textTextureStripes, m_grid.columns(), m_grid.rows(), m_stripeCount);
    }
    return level;
}
