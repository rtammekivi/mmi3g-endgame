/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 fabsf=0x08049f68 sqrtf=0x08049788 */
#include "CSensorPhalanx.h"

float absolute(float value) __asm__("fabsf");
float squareRoot(float value) __asm__("sqrtf");

extern const char formatBackwards[] __asm__("s_09a1ad2c");
extern const char textSignalLost[] __asm__("s_09a1ad60");
extern const char textSignalBack[] __asm__("s_09a1ad88");

enum { SIGNAL_PRESENT, SIGNAL_LOSING, SIGNAL_LOST, SIGNAL_RETURNING };

void CSensorPhalanx::checkWheelSignal()
{
    if (m_calibration.invertedCount() > 2) {
        if (m_checkCount == 0) {
            m_checkMileage = mileage();
            float x;
            float y;
            m_calibration.distance(m_gps.longitude(), m_gps.latitude(), &x, &y);
            m_checkDistance = x * x + y * y;
        }
        m_checkCount++;
        if (m_quality.isInverted())
            m_reverseCount++;
        if (m_checkCount > 2 && !m_isChecked)
            m_isChecked = 1;
    } else {
        if (m_checkCount > 0) {
            if (m_checkCount > 2 && m_isChecked) {
                int distance = mileage() - m_checkMileage;
                float x;
                float y;
                m_calibration.distance(m_gps.longitude(), m_gps.latitude(), &x, &y);
                float deviation = squareRoot(absolute(m_checkDistance - (x * x + y * y)));
                if (m_reverseCount == 0 && !(deviation < 20.0f) && m_quality.quality() > 0) {
                    trace(TRACE_WARNING, formatBackwards, distance, deviation);
                    m_calibration.requestReset();
                    onWheelBackwards();
                }
                m_isChecked = 0;
            }
            m_checkCount--;
        }
        if (m_reverseCount > 0)
            m_reverseCount--;
    }
    if (m_gps.fix() > 1 && m_gps.metresPerSecond() > 19) {
        switch (m_signalState) {
        case SIGNAL_PRESENT:
            m_signalCount = m_wheel.count(0);
            m_signalTime = m_lastTime;
            m_signalState = SIGNAL_LOSING;
            break;
        case SIGNAL_LOSING:
            if (m_signalCount == m_wheel.count(0)) {
                if ((unsigned short)(m_lastTime - m_signalTime) > 999) {
                    m_signalState = SIGNAL_LOST;
                    trace(TRACE_WARNING, textSignalLost);
                    onWheelSignal(0);
                }
            } else {
                m_signalState = SIGNAL_PRESENT;
            }
            break;
        case SIGNAL_LOST:
            m_signalCount = m_wheel.count(0);
            m_signalTime = m_lastTime;
            m_signalState = SIGNAL_RETURNING;
            break;
        case SIGNAL_RETURNING:
            if (m_signalCount != m_wheel.count(0)) {
                m_signalCount = m_wheel.count(0);
                if ((unsigned short)(m_lastTime - m_signalTime) > 999) {
                    m_signalState = SIGNAL_PRESENT;
                    trace(TRACE_WARNING, textSignalBack);
                    onWheelSignal(1);
                }
            } else {
                m_signalState = SIGNAL_LOST;
            }
            break;
        }
    } else {
        switch (m_signalState) {
        case SIGNAL_LOSING:
            m_signalState = SIGNAL_PRESENT;
            break;
        case SIGNAL_RETURNING:
            m_signalState = SIGNAL_LOST;
            break;
        }
    }
}
