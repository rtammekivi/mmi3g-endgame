/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 arcSine=0x0804cea8 */
#include "CSensorPhalanx.h"

extern "C" float absolute(float value) __asm__("FUN_08049f68");
extern "C" float arcSine(float value);

enum { HAS_ACCELERATION = 1, HAS_TURN_RATE = 2, LIMIT = 1000, MIN_COUNT = 1000 };

extern const char formatCorrelation[] __asm__("s_09a1acbc");

void CSensorPhalanx::checkGyro(const CSensorMotionTelegram &telegram)
{
    if ((telegram.m_flags & 1) && telegram.m_acceleration < LIMIT && telegram.m_acceleration > -LIMIT) {
        float acceleration = telegram.m_acceleration * 0.00981f;
        acceleration = (m_accelerations[m_accelerationIndex] * 4 + acceleration) * 0.2f;
        m_accelerationIndex++;
        if (m_accelerationIndex >= AccelerationCount)
            m_accelerationIndex = 0;
        float ratio = (m_motion.acceleration() - m_accelerations[m_accelerationIndex]) * 0.101936795f;
        m_accelerations[m_accelerationIndex] = acceleration;
        if (ratio <= 1.0f && ratio >= -1.0f)
            m_data.m_68 = arcSine(ratio) * -57.295776f;
    }
    if ((telegram.m_flags >> 1 & 1) && telegram.m_turnRate < LIMIT && telegram.m_turnRate > -LIMIT) {
        m_turnRate = (m_turnRate * 9 - telegram.m_turnRate * 0.00981f) * 0.1f;
        if (m_motion.speed() > 15 && absolute(m_turnCorrelation) > 0.1f) {
            m_correlation.add(m_turnCorrelation, m_turnRate);
            if (m_correlation.count() > MIN_COUNT && m_correlation.varianceY() > 0.2f && m_correlation.correlation() < 0.5f) {
                trace(TRACE_WARNING, formatCorrelation, m_correlation.correlation());
                onBadGyro();
                m_correlation.clear();
            }
        }
    }
}
