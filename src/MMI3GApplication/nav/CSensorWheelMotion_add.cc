/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 */
#include "CSensorPhalanx.h"

extern "C" float absolute(float value) __asm__("FUN_08049f68");
extern "C" int magnitude(int value) __asm__("FUN_08049574");

enum { MAX_IGNORED = 3, COUNT_MASK = 0x7fff, COUNT_START = 0x7ff };

extern unsigned short roverPulseTime __asm__("d_09a5f9f0");
extern const char formatRoverPulse[] __asm__("s_09a1c3d0");
extern const char formatStartup[] __asm__("s_09a1c3f0");

void CSensorWheelMotion::add(float time, float counts, int difference)
{
    if (time == 0)
        return;
    float scale = sensorPhalanx()->m_calibration.wheelScale();
    if (scale == 0) {
        m_angle = counts;
        return;
    }
    m_isValid = 1;
    if (roverPulseTime && time > roverPulseTime && counts == 1.0f && scale != 0) {
        if (m_ignoredCount > MAX_IGNORED)
            counts = 0;
        m_ignoredCount++;
    } else {
        if (m_ignoredCount > MAX_IGNORED) {
            int ignored = m_ignoredCount - MAX_IGNORED;
            float distance = absolute(scale * ignored);
            sensorPhalanx()->trace(TRACE_WARNING, formatRoverPulse, ignored, distance);
        }
        m_ignoredCount = 0;
    }
    float distance = scale * counts;
    if (sensorPhalanx()->m_quality.isInverted()
        || (sensorPhalanx()->m_quality.changeCount() <= 9 && sensorPhalanx()->m_calibration.invertedCount() > 2)) {
        distance = -distance;
        difference = -difference;
    }
    float length = absolute(distance);
    int speed = 0;
    int acceleration = 0;
    if (m_speed < 100.0f) {
        speed = (int)(length * 360.0f / time);
        acceleration = magnitude((m_lastWheelSpeed - speed) * (unsigned short)(int)time / 360);
        m_lastWheelSpeed = speed;
    }
    int isJump = speed > 750 || acceleration > 25;
    if (isJump
        && ((sensorPhalanx()->m_wheel.count(0) & COUNT_MASK) == 0 || sensorPhalanx()->m_wheel.count(0) == COUNT_START)) {
        sensorPhalanx()->trace(TRACE_IMPORTANT, formatStartup, distance, counts, speed, acceleration);
        m_isValid = 0;
        counts = 0;
        distance = 0;
        length = 0;
    }
    m_distance = distance;
    m_angle = counts;
    m_36 += counts;
    sensorPhalanx()->m_quality.addDistance(length);
    m_distances[m_nextSample] = counts;
    m_differences[m_nextSample] = difference;
    m_times[m_nextSample] = time;
    m_nextSample = (m_nextSample + 1) % SampleCount;
    if (m_sampleCount < SampleCount)
        m_sampleCount++;
    evaluate(time);
}
