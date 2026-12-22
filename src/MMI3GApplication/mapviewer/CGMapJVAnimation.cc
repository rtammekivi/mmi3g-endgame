/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb -Isrc/MMI3GApplication/mapviewer -Isrc/MMI3GApplication/profilemanager -Isrc/MMI3GApplication/hydra */
/* asmtree-syms: _ZN16CGMapJVAnimationC1Ev=0x080c03c8 _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memcpy=0x08049910 memset=0x0804b7cc __fpscr_values=0x09a61230 */
#define CHBSTRING_INLINE_COMPARE_ASSIGN
#include "CGMapJVRenderer.h"
#include "CHBTrace.h"

extern "C" void *memset(void *destination, int value, unsigned size);
extern "C" void *memcpy(void *destination, const void *source, unsigned size);

extern const CHBTraceInfo traceAnimate __asm__("d_09a6c5b8");
extern const char s_current[] __asm__("s_093e131c");

CGMapJVAnimation::CGMapJVAnimation()
{
    memset(&m_current, 0, sizeof m_current);
    m_steps = 0;
    m_step.m_scale = 0.0f;
    m_step.m_angleX = 0.0f;
    m_step.m_x = 0.0f;
    m_step.m_y = 0.0f;
    m_step.m_angleZ = 0.0f;
}

int CGMapJVAnimation::animate(CGMapJVTransformation *transformation)
{
    CHBTrace trace(&traceAnimate);
    int isRunning = 0;
    if (m_steps) {
        m_current.m_scale += m_step.m_scale;
        m_current.m_angleX += m_step.m_angleX;
        m_current.m_x += m_step.m_x;
        m_current.m_y += m_step.m_y;
        m_current.m_angleZ += m_step.m_angleZ;
        trace.info(s_current, m_current.m_scale, m_current.m_angleX, m_current.m_x, m_current.m_y,
                   m_current.m_angleZ);
        memcpy(transformation, &m_current, sizeof m_current);
        isRunning = --m_steps != 0;
    }
    return isRunning;
}
