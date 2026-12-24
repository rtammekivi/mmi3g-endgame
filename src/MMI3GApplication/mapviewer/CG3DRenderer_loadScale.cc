/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZGVZ9binaryLogdE4base=0x09d89aa8 _ZZ9binaryLogdE4base=0x09d89cf0 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN15CMapPerspectiveC1Ev=0x08d314ec */
#include "CG3DRenderer.h"

struct CMapPerspective {
    CMapPerspective();

    float m_angle;
    float m_tilt;
    float m_nearPlane;
    float m_farPlane;
    float m_range;
    float m_scale;
};

double computeLog(double value, int isDecimal) __asm__("FUN_0804b858");
double squareRoot(double value) __asm__("FUN_08048dcc");
double tangent(double angle) __asm__("FUN_0804bd44");

extern const CHBTraceInfo traceScaleToLoadData __asm__("d_09d89fec");
extern const char textNoPerspective[] __asm__("s_09a0a768");

static inline double log(double value)
{
    return computeLog(value, 0);
}

static inline double binaryLog(double value)
{
    static double base = log(2.0);
    return log(value) / base;
}

template <typename T> static inline T power(T value, int exponent)
{
    unsigned count = exponent;
    if (exponent < 0)
        count = -exponent;
    for (T result = 1;; value *= value) {
        if (count & 1)
            result *= value;
        if ((count >>= 1) == 0)
            return exponent < 0 ? T(1) / result : result;
    }
}

static inline float larger(float a, float b)
{
    return a > b ? a : b;
}

float CG3DRenderer::scaleToLoadData(float scale) const
{
    CHBTrace trace(&traceScaleToLoadData);
    float loadScale = scale;
    if (m_projection) {
        CMapPerspective perspective;
        if (m_styles && m_styles->m_style->findPerspective((unsigned)scale, perspective) == 1) {
            const SGGlobePoint &size = m_projection->window().size();
            int width = size.m_x;
            int height = size.m_y;
            float viewScale = m_projection->m_scale;
            float distance = height / (2 * tangent(perspective.m_angle / 114.59155902616465));
            float farWidth = width * (perspective.m_farPlane + distance) * (1.0f / distance);
            float length = squareRoot(power(farWidth * 0.5, 2) + power(perspective.m_farPlane + distance, 2));
            float extent = larger(farWidth, length);
            float ratio = scale * viewScale / width;
            float area = extent / (1.0f / ratio * m_projection->m_pixelRatio);
            float pixels = 1.0f / ratio;
            float tileExtent = area / 7.0f;
            float level = binaryLog(m_heightArea.m_height / tileExtent);
            float wholeLevel = (int)level;
            float coarseLevel = binaryLog(m_heightArea.m_height / (area / 10.0f));
            float wholeCoarseLevel = (int)coarseLevel;
            int exponent;
            float tiles;
            if (coarseLevel - wholeCoarseLevel > level - wholeLevel) {
                exponent = (int)wholeLevel;
                tiles = 12.0f;
            } else {
                exponent = (int)wholeCoarseLevel;
                tiles = 17.0f;
            }
            scale *= m_heightArea.width() / power(2.0f, exponent);
            float tileLength = m_textureLength / tiles / pixels;
            scale /= tileLength;
            loadScale = (int)(scale * m_styles->m_style->m_loadScale);
        } else {
            trace.info(textNoPerspective);
        }
    } else {
        loadScale = 0;
    }
    return loadScale;
}
