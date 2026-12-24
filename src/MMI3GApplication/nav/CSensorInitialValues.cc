/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 _ZN20CSensorInitialValuesC1Ev=0x0937b868 absolute=0x08049f68 */
#include "CSensorPhalanx.h"

extern "C" float absolute(float value);
extern float configuredGyroRange __asm__("d_09a5fa10");

inline float defaultGyroScale(CSensorPhalanx *)
{
    if (configuredGyroRange > 0)
        return 25.0f / configuredGyroRange * 0.16f * 0.017453292f;
    return 0.0027f;
}
extern const char textCleared[] __asm__("s_09a1b8d0");
extern const char textRejected[] __asm__("s_09a1b9e0");
extern const char formatOld[] __asm__("s_09a1bb08");
extern const char formatNew[] __asm__("s_09a1bb30");
extern const char formatResult[] __asm__("s_09a1bb58");

void CSensorInitialValues::clear()
{
    m_count = 0;
    m_gyroOffset = 0;
    m_gyroScale = defaultGyroScale(sensorPhalanx());
    m_wheelScale = 0.005f;
    m_gyroTolerance = absolute(m_gyroScale);
    m_wheelTolerance = absolute(m_wheelScale);
    sensorPhalanx()->trace(TRACE_WARNING, textCleared);
}

CSensorInitialValues::CSensorInitialValues()
    : m_gyroOffset(0), m_gyroScale(0), m_wheelScale(0), m_count(0), m_gyroTolerance(0), m_wheelTolerance(0)
{
}

int CSensorInitialValues::set(unsigned short count, float gyroOffset, const float gyroScale, float wheelScale)
{
    int isValid = 1;
    if (count < 1 || count > 10)
        isValid = 0;
    if (!(wheelScale > 0))
        isValid = 0;
    if (isValid) {
        m_gyroOffset = gyroOffset;
        m_gyroScale = gyroScale;
        m_count = count;
        m_wheelScale = wheelScale;
        m_gyroTolerance = absolute(m_gyroScale * 0.1f / m_count);
        m_wheelTolerance = absolute(m_wheelScale * 0.1f / m_count);
    } else {
        sensorPhalanx()->trace(TRACE_WARNING, textRejected, count);
        clear();
    }
    return isValid;
}

void CSensorInitialValues::add(float gyroOffset, float gyroScale, float wheelScale)
{
    sensorPhalanx()->trace(TRACE_ALWAYS, formatOld, m_count, m_gyroScale, m_gyroOffset, m_wheelScale);
    if (m_count <= 9)
        m_count++;
    sensorPhalanx()->trace(TRACE_ALWAYS, formatNew, m_count, gyroScale, gyroOffset, wheelScale);
    m_gyroOffset *= m_count - 1;
    m_gyroScale *= m_count - 1;
    m_wheelScale *= m_count - 1;
    m_gyroOffset += gyroOffset;
    m_gyroScale += gyroScale;
    m_wheelScale += wheelScale;
    m_gyroOffset /= m_count;
    m_gyroScale /= m_count;
    m_wheelScale /= m_count;
    m_gyroTolerance = absolute(m_gyroScale * 0.1f / m_count);
    m_wheelTolerance = absolute(m_wheelScale * 0.1f / m_count);
    sensorPhalanx()->trace(TRACE_ALWAYS, formatResult, m_count, m_gyroScale, m_gyroOffset, m_wheelScale);
}

int CSensorInitialValues::release()
{
    if (m_count == 0)
        return 0;
    if (m_count > 2) {
        m_count--;
        return 0;
    }
    clear();
    return 1;
}
