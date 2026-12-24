/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 absolute=0x08049f68 */
#include "CSensorPhalanx.h"

extern "C" float absolute(float value);

extern const char textNone[] __asm__("s_09a1b9a0");
extern const char formatHeading[] __asm__("s_09a1b9a4");
extern const char formatTurns[] __asm__("s_09a1b9c0");

void CGyroKalman::checkHeading(const char *title)
{
    float heading = m_heading;
    if (absolute(heading) > 1000000.0f) {
        sensorPhalanx()->trace(TRACE_WARNING, formatHeading, heading, title ? title : textNone);
        m_flags |= FLAG_RESTARTED;
    } else {
        int turns = (int)(heading * 0.15915494f) - (heading < 0);
        if (turns) {
            if (turns < -2 || turns > 2) {
                sensorPhalanx()->trace(TRACE_WARNING, formatTurns, heading, turns, title ? title : textNone);
                m_flags |= FLAG_RESTARTED;
            }
            heading -= turns * 6.2831855f;
        }
        if (!(heading < 6.2831855f))
            heading -= 6.2831855f;
        else if (heading < 0)
            heading += 6.2831855f;
    }
    m_heading = heading;
}
