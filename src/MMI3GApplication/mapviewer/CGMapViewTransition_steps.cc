/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c memcpy=0x08049910 __fpscr_values=0x09a61230 */
#include "CHBTrace.h"

struct SGMapViewPose {
    float m_scale;
    float m_angle;
    float m_x;
    float m_y;
    float m_z;
};

extern const CHBTraceInfo traceSetTransition __asm__("d_09a6c5c4");
extern const char s_093e12d4[];
extern const char s_093e12e0[];

inline float perStep(const float &to, const float &from, const unsigned &steps)
{
    return (to - from) / steps;
}

class CGMapViewTransition {
public:
    void set(const SGMapViewPose &from, const SGMapViewPose &to, unsigned steps) __asm__("FUN_080c040c");

private:
    SGMapViewPose m_pose;
    unsigned m_steps;
    SGMapViewPose m_step;
};

void CGMapViewTransition::set(const SGMapViewPose &from, const SGMapViewPose &to, unsigned steps)
{
    CHBTrace trace(&traceSetTransition);
    m_steps = steps;
    m_pose = from;
    trace.info(s_093e12d4, m_steps);
    if (m_steps) {
        m_step.m_scale = perStep(to.m_scale, from.m_scale, m_steps);
        m_step.m_angle = perStep(to.m_angle, from.m_angle, m_steps);
        m_step.m_x = perStep(to.m_x, from.m_x, m_steps);
        m_step.m_y = perStep(to.m_y, from.m_y, m_steps);
        m_step.m_z = perStep(to.m_z, from.m_z, m_steps);
        trace.info(s_093e12e0, m_step.m_scale, m_step.m_angle, m_step.m_x, m_step.m_y, m_step.m_z);
    }
}
