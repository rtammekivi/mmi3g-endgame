/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fcheck-new -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c __fpscr_values=0x09a61230 _ZTV30CGMapSoftScrollingCurveProfile=0x09a172c8 _ZN30CGMapSoftScrollingCurveProfileC2Ev=0x0935fa0c */
#include "CGMapSoftScrollingCurveProfile.h"
#include "CHBTrace.h"

double _Sin(double angle, unsigned quadrant) __asm__("FUN_080490c0");
double squareRoot(double value) __asm__("FUN_08048dcc");
extern const CHBTraceInfo traceGetOffset __asm__("d_09d8be28");
extern const char msgOffset[] __asm__("s_09a171f8");
extern const char msgSpeed[] __asm__("s_09a17240");

inline double sine(double angle) { return _Sin(angle, 0); }
inline double cosine(double angle) { return _Sin(angle, 1); }
inline double CGMapScrollOffset::length() const { return squareRoot(m_x * m_x + m_y * m_y); }

CGMapSoftScrollingCurveProfile::CGMapSoftScrollingCurveProfile()
    : m_angle(0), m_speed(30), m_interval(0.8), m_acceleration(0.2), m_offset(0, 0), m_time(0)
{
    m_fullOffset.m_x = sine(m_angle) * m_speed;
    m_fullOffset.m_y = cosine(m_angle) * m_speed;
    m_isFullSpeed = 0;
    m_startSpeed = 0;
}

void CGMapSoftScrollingCurveProfile::setAngle(const double &angle)
{
    const double speed = m_offset.length();
    m_angle = angle;
    m_fullOffset.m_x = sine(m_angle) * m_speed;
    m_fullOffset.m_y = cosine(m_angle) * m_speed;
    m_offset.setX(sine(m_angle) * speed);
    m_offset.setY(cosine(m_angle) * speed);
}

void CGMapSoftScrollingCurveProfile::setAcceleration(double acceleration)
{
    const double speed = m_offset.length();
    m_acceleration = acceleration;
    m_time = squareRoot(speed / m_acceleration);
}

const CGMapScrollOffset &CGMapSoftScrollingCurveProfileParabola::getOffset()
{
    CHBTrace trace(&traceGetOffset);
    if (m_isFullSpeed) {
        m_offset = m_fullOffset;
    } else {
        m_time += m_interval;
        const float speed = m_acceleration * m_time * m_time + m_startSpeed;
        if (!(speed > m_speed)) {
            m_offset.setX(sine(m_angle) * speed);
            m_offset.setY(cosine(m_angle) * speed);
        } else {
            m_isFullSpeed = 1;
            m_offset = m_fullOffset;
        }
    }
    trace.info(msgOffset, m_offset.m_x, m_offset.m_y);
    trace.info(msgSpeed, m_offset.length());
    return m_offset;
}
