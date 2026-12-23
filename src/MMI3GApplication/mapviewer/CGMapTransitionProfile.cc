/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __fpscr_values=0x09a61230 _ZTV22CGMapTransitionProfile=0x09a171cc _ZN22CGMapTransitionProfileC2Ev=0x0935f714 */
#include "CGMapTransitionProfile.h"
#include "CHBTrace.h"

float absolute(float value) __asm__("FUN_08049f68");
float roundUp(float value) __asm__("FUN_0804c594");
extern const CHBTraceInfo traceNext __asm__("d_09d8be10");
extern const CHBTraceInfo traceInit __asm__("d_09d8be1c");
extern const char msgInit[] __asm__("s_09a170a8");
extern const char msgNext[] __asm__("s_09a170f0");

CGMapTransitionProfile::CGMapTransitionProfile() : m_current(0.0f), m_target(0.0f), m_speed(0.0f), m_offset(0.0f)
{
}

void CGMapTransitionProfileLinear::init()
{
    CHBTrace trace(&traceInit);
    if (m_current != m_target) {
        const float distance = m_target - m_current;
        m_step = distance / roundUp(absolute(distance / m_speed));
    }
    trace.info(msgInit, m_target - m_current, (m_target - m_current) / m_speed, m_step);
}

float CGMapTransitionProfileLinear::next(unsigned steps)
{
    CHBTrace trace(&traceNext);
    const float distance = m_target - m_current;
    trace.info(msgNext, m_current, m_target, distance, m_step);
    if (m_target != m_current) {
        const float step = (float)steps * m_step;
        if (!(absolute(m_target - m_current) > absolute(step))) {
            m_current = m_target;
            return m_current;
        }
        m_current += step;
    }
    return m_current;
}
