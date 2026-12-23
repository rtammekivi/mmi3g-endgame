/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __fpscr_values=0x09a61230 _ZN13CGMapRotationC1Ejjf=0x0935edd4 */
#include "CHBTrace.h"

float absolute(float value) __asm__("FUN_08049f68");
float modulo(float value, float divisor) __asm__("FUN_08048d40");
void hbAssertFailed(int line, const char *file) __asm__("FUN_08084cfc");
extern const CHBTraceInfo traceUpdate __asm__("d_09d8bde0");
extern const char msgUpdate[] __asm__("s_09a16f0c");
extern const char s_CGMapRotation_cpp[] __asm__("s_09a16ef8");

class CGMapRotation {
public:
    CGMapRotation(unsigned tolerance, unsigned interval, float damping);
    unsigned update(short &rotation, int desired, unsigned elapsed) const __asm__("FUN_0935ee64");

private:
    float m_tolerance;
    unsigned m_interval;
    float m_damping;
};

CGMapRotation::CGMapRotation(unsigned tolerance, unsigned interval, float damping)
    : m_tolerance(tolerance), m_interval(interval), m_damping(damping)
{
    if (!(m_damping > 0.0f && m_damping < 1.0f))
        hbAssertFailed(53, s_CGMapRotation_cpp);
    if (!m_interval)
        hbAssertFailed(54, s_CGMapRotation_cpp);
}

inline float normalized(float angle)
{
    const float result = modulo(angle, 360.0f);
    return result < 0.0f ? result + 360.0f : result;
}

unsigned CGMapRotation::update(short &rotation, int desired, unsigned elapsed) const
{
    CHBTrace trace(&traceUpdate);
    float difference = normalized(desired) - rotation;
    const float direct = absolute(difference);
    float distance = direct;
    unsigned next = m_interval;
    if (direct > 180.0f) {
        const float opposite = 360.0f - direct;
        difference = difference > 0.0f ? -opposite : opposite;
        distance = absolute(difference);
    }
    if (m_tolerance == 0.0f || !(distance > m_tolerance)) {
        rotation = desired;
        next = 0;
    } else {
        const float step = m_damping * difference;
        rotation = (short)normalized(rotation + step);
    }
    if (trace.isEnabled(64))
        trace.debug(msgUpdate, difference, rotation, desired, elapsed, next);
    return next;
}
