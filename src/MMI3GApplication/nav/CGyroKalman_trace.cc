/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 absolute=0x08049f68 strlen=0x0804cc08 snprintf=0x080492f0 */
#include "CSensorPhalanx.h"

extern "C" {
float absolute(float value);
unsigned strlen(const char *text);
int snprintf(char *text, unsigned size, const char *format, ...);
}

extern const char textNone[] __asm__("s_09a1b9a0");
extern const char formatHeading[] __asm__("s_09a1b9a4");
extern const char formatTurns[] __asm__("s_09a1b9c0");
extern const char formatState[] __asm__("s_09a1ba34");
extern const char formatVariance[] __asm__("s_09a1baa0");
extern const char formatVariances[] __asm__("s_09a1baa4");
extern const char formatStandstills[] __asm__("s_09a1bab8");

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

void CGyroKalman::trace()
{
    char text[250];
    int standing = 1;
    int moving = 0;
    if (!hasHeading())
        return;
    int heading = (int)(m_heading * 57.295776f * 10.0f);
    int latitude = (int)(m_latitude.value() * 57.295776f * 100000.0f);
    int longitude = (int)(m_longitude.value() * 57.295776f * 100000.0f);
    m_correctionCount = 0;
    sensorPhalanx()->trace(TRACE_ALWAYS, formatState, m_gyroScale, m_gyroOffset, m_wheelScale, latitude, longitude, heading,
        m_1084, m_correctionCount, m_isStandstill ? standing : moving, m_initial.count(), m_initial.gyroScale(),
        m_initial.gyroOffset(), m_initial.wheelScale());
    text[0] = 0;
    for (int i = 0; i < 6; i++) {
        unsigned length = strlen(text);
        snprintf(text + length, sizeof(text) - length, formatVariance, m_covariance[i][i]);
    }
    sensorPhalanx()->trace(TRACE_ALWAYS, formatVariances, 6, text);
    m_bias.trace();
    sensorPhalanx()->trace(TRACE_INFO, formatStandstills, m_movementCount, m_unmarkedCount);
}
