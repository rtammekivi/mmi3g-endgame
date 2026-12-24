/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17CGPointerListBaseC2Ev=0x0805f2ec _ZN17CGPointerListBaseD2Ev=0x0805f374 __fpscr_values=0x09a61230 _ZN11CScreenRectC1ERK12CScreenPointRK11CScreenSize=0x080bc2a0 */
#include "CGTexRenderer.h"
#include "CGGRJobContext.h"
#include "CGGRTileRenderer.h"

extern "C" double ceil(double value) __asm__("FUN_080494b0");
extern "C" float floorf(float value) __asm__("FUN_0804cde4");
extern "C" float ceilf(float value) __asm__("FUN_0804c594");
extern "C" void glPushMatrix() __asm__("FUN_0804c0a8");
extern "C" void glPopMatrix() __asm__("FUN_0804b564");
extern "C" void glMultMatrixf(const float *matrix) __asm__("FUN_08049ea4");
extern "C" void glScalef(float x, float y, float z) __asm__("FUN_0804c968");
void toMatrix(const CGGRTransform &transform, float *matrix) __asm__("FUN_09259994");

extern const CHBTraceInfo traceCGTexRendererRender __asm__("d_09d8a2e0");
extern const char textRendering[] __asm__("s_09a0c760");
extern const char textMatrixRow[] __asm__("s_09a0c78c");

CScreenRect &clip(CScreenRect &rect, const CScreenRect &area) __asm__("FUN_08d51ac0");

struct SGTexCorner {
    SGTexCorner(double x, double y) : m_x(x), m_y(y) {}
    ~SGTexCorner() {}

    double m_x;
    double m_y;
};

inline SGGRPoint translationOf(const CGGRTransform &transform)
{
    return SGGRPoint(transform.m_values[0][2], transform.m_values[1][2]);
}

inline double scaleOf(const CGGRTransform &transform)
{
    return sqrt(transform.m_values[0][0] * transform.m_values[0][0] + transform.m_values[1][0] * transform.m_values[1][0]);
}

void CGTexRenderer::render(const CGGRTransform &transform, const CScreenRect &area, CGMapRenderTarget *const target, float scale, float longest, const CGGRStopFlag *isStopped, int level, int features, int isMarked, CGGRTileSource *source)
{
    CHBTrace trace(&traceCGTexRendererRender);
    trace.info(textRendering, area.x(), area.y(), area.right(), area.bottom(), scale);
    SGTexCorner corners[4] = {
        SGTexCorner(area.x(), area.y()),
        SGTexCorner(area.right(), area.y()),
        SGTexCorner(area.right(), area.bottom()),
        SGTexCorner(area.x(), area.bottom()),
    };
    CGSceneryPointerList<CGGRTile> visible;
    for (int i = 0; i < m_visible.m_count; i++) {
        CGGRTile *tile = m_visible[i];
        if (tile) {
            const CGGRTransform &placement = tile->m_transform;
            SGGRPoint from = placement * SGGRPoint(tile->m_from.x(), tile->m_from.y());
            SGGRPoint to = placement * SGGRPoint(tile->m_to.x(), tile->m_to.y());
            SGGRPoint size(to.x() - from.x(), to.y() - from.y());
            CScreenRect bounds(CScreenPoint((int)from.x(), (int)from.y()), CScreenSize((int)ceil(size.x()), (int)ceil(size.y())));
            clip(bounds, area);
            if (bounds.isEmpty() != true)
                visible.append(tile);
        }
    }
    m_tiles->setTiles((const CGGRTileList &)visible);
    if (trace.isEnabled(8)) {
        float matrix[16];
        toMatrix(transform, matrix);
        for (int row = 0; row < 4; row++)
            trace.info(textMatrixRow, row, matrix[row], matrix[row + 4], matrix[row + 8], matrix[row + 12]);
    }
    SGGRJobContext context = m_tiles->createContext(transform, (CGGRTileSource *)corners, target, scale, isStopped, (CGGRGraphics *)m_device, 0, 0, level, 0, longest, features);
    m_tiles->draw((CGGRDrawContext *)&context, (CGGRTileOverlay *)corners, isMarked, source);
    if (m_pattern && m_scale > 0 && scaleOf(transform) > m_scale) {
        CScreenPoint first((int)floorf(area.x() / 0.0072f), area.y() * 90);
        CScreenSize count((int)ceilf(area.right() / 0.0072f) - first.x(), area.bottom() * 90 - first.y());
        CScreenPoint offset((int)(translationOf(transform).x() / scaleOf(transform) / 0.0072 + 0.5), (int)(translationOf(transform).y() / scaleOf(transform) * 90 + 0.5));
        glPushMatrix();
        float matrix[16];
        toMatrix(transform, matrix);
        matrix[12] = 0;
        matrix[13] = 0;
        glMultMatrixf(matrix);
        glScalef(0.0072f, 1.0f / 90, 0.01f);
        m_pattern->draw(CScreenRect(first, count), offset);
        glPopMatrix();
    }
    m_tiles->finish((CGGRDrawContext *)&context);
}
