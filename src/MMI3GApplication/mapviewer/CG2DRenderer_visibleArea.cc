/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/hb */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10SG2DCornerC1Ev=0x08d35fc8 _ZN10SG2DCornerC1ERK12CScreenPointRKf=0x092e1f8e _ZN10SG2DCornerD1Ev=0x08d35c90 _ZN7CHBListI10SG2DCornerE6resizeEiRKS0_=0x092e6cf0 _ZN7CHBListI10SG2DCornerE7reserveEi=0x092e6c20 _ZN7CHBListI10SG2DCornerE6insertEiiPKS0_=0x092e6d70 */
#include "CG2DRenderer.h"
#include "CHBTrace.h"

extern "C" double sqrt(double value) __asm__("FUN_08048dcc");

extern const CHBTraceInfo traceGetVisibleArea __asm__("d_09d8a498");
extern const char textExtension[] __asm__("s_09a0d028");
extern const char textViewport[] __asm__("s_09a0d054");
extern const char textDisplayCorner[] __asm__("s_09a0d070");
extern const char textWorldCorner[] __asm__("s_09a0d090");

template <> void CHBList<SG2DCorner>::resize(int count, const SG2DCorner &fill);
template <> void CHBList<SG2DCorner>::reserve(int count);
template <> void CHBList<SG2DCorner>::insert(int index, int count, const SG2DCorner *values);

static inline void append(CHBList<SG2DCorner> &corners, const SG2DCorner &corner)
{
    corners.insert(corners.m_count, 1, &corner);
}

struct SG2DCornerPosition : SGGlobePosition {
    SG2DCornerPosition(double x, double y) : SGGlobePosition(x, y) {}
    ~SG2DCornerPosition() {}
};

void CG2DRenderer::visibleArea(CHBList<SG2DCorner> &corners, int &scale, const CGGlobeCamera &camera, int mode)
{
    enum { CornerCount = 4 };

    CHBTrace trace(&traceGetVisibleArea);
    CScreenPoint low(0, 0);
    CScreenPoint high(0, 0);
    const SGGlobeWindow &window = camera.window();
    m_context.m_device->m_size = window.size();
    computeExtension(camera, low, high, mode);
    trace.info(textExtension, low.x(), low.y(), high.x(), high.y());
    trace.info(textViewport, window.size().m_x, window.size().m_y);
    const double *matrix = camera.viewMatrix();
    float factor = sqrt(matrix[0] * matrix[0] + matrix[3] * matrix[3]);
    corners.resize(0, SG2DCorner());
    corners.reserve(CornerCount);
    SG2DCornerPosition positions[CornerCount] = {
        SG2DCornerPosition(-low.x(), -low.y()),
        SG2DCornerPosition(window.size().m_x + high.x(), -low.y()),
        SG2DCornerPosition(window.size().m_x + high.x(), window.size().m_y + high.y()),
        SG2DCornerPosition(-low.x(), window.size().m_y + high.y())
    };
    for (unsigned i = 0; i < CornerCount; i++) {
        trace.info(textDisplayCorner, i, positions[i].x(), positions[i].y());
        camera.fromMap(positions[i]);
        trace.info(textWorldCorner, i, positions[i].x(), positions[i].y());
        append(corners, SG2DCorner(CScreenPoint((int)positions[i].x(), (int)positions[i].y()), factor));
    }
    scale = (int)camera.pose().zoom();
}
