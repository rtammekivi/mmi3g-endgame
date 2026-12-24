/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CSensorPhalanx.h"

extern "C" int magnitude(int value) __asm__("FUN_08049574");

extern const char formatPolarity[] __asm__("s_09a1c4b4");

enum { MAX_DIRECTION = 10 };

void CSensorGyroQuality::trace() const
{
    sensorPhalanx()->trace(TRACE_ALWAYS, formatPolarity, m_direction, m_changeCount);
}

int CSensorGyroQuality::quality() const
{
    int quality = 0;
    if (magnitude(m_direction) > 2) {
        quality = 75;
        if (m_changeCount > 3)
            quality = 100;
    }
    return quality;
}

void CSensorGyroQuality::addDistance(float distance)
{
    m_distance += distance;
    if (m_distance > 250.0f && sensorPhalanx()->speed() >= 40.0f) {
        if (m_isReverse) {
            if (++m_direction > MAX_DIRECTION)
                m_direction = MAX_DIRECTION;
        } else {
            if (--m_direction < -MAX_DIRECTION)
                m_direction = -MAX_DIRECTION;
        }
        m_distance = 0;
    }
}
