/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 memcpy=0x08049910 absolute=0x08049f68 __sdivsi3_i4=0x08048e3c __movstrSI12_i4=0x0804d180 */
#include "CSensorPhalanx.h"

extern "C" float absolute(float value);

extern unsigned short sampleCapacity __asm__("d_09a5fa00");
extern unsigned short standstillLimit __asm__("d_09a5fa04");
extern unsigned short isOffsetMeasured __asm__("d_09a5f9fc");
extern const char g_moveNoGal[] __asm__("s_09a1bd34");
extern const char g_moveTimeout[] __asm__("s_09a1bd4c");
extern const char g_moveOff[] __asm__("s_09a1bd64");
extern int isWheelChecked __asm__("d_09a5f9e0");

enum { MovementTimeout = 2000 };

void CGyroKalman::addSensors(const CSensorSampleTelegram &telegram)
{
    sensorPhalanx()->onGyroSample(telegram.m_value, telegram.m_angle);
    if ((m_flags >> 3 & 1) && isWheelChecked && m_isMovementLeft) {
        m_912 = 0;
        m_908 = 0;
        m_count690 = 0;
        m_isStanding = 1;
    } else if (sensorPhalanx()->isWheelMissing() && sensorPhalanx()->m_wheel.updateCount() > 1)
        addMovingSample(CSample(telegram.m_angle, telegram.m_time, telegram.m_value));
    else
        addSample(CSample(telegram.m_angle, telegram.m_time, telegram.m_value));
}

void CGyroKalman::addSample(const CSample &sample)
{
    m_samples[m_nextSample] = sample;
    m_nextSample = (m_nextSample + 1) % sampleCapacity;
    if (m_sampleCount < sampleCapacity - 1) {
        m_sampleCount++;
    } else {
        m_lastAngle = m_samples[m_firstSample].m_angle;
        m_angle = m_samples[m_firstSample].m_angle;
        m_lastTime = m_samples[m_firstSample].m_time;
        m_lastValue = m_samples[m_firstSample].m_value;
        m_firstSample = (m_firstSample + 1) % sampleCapacity;
    }
}

int CGyroKalman::checkMovement(int isStanding)
{
    if (!isStanding) {
        if (!checkSamples()) {
            if (!m_movementStart) {
                m_unmarkedCount++;
                m_isMovementLeft = 1;
                sensorPhalanx()->trace(6, g_moveNoGal, m_movementCount, m_unmarkedCount);
            }
            m_movementStart = m_angle;
        }
        if (m_movementStart) {
            int elapsed = m_angle - m_movementStart;
            if ((unsigned short)elapsed > MovementTimeout) {
                sensorPhalanx()->trace(6, g_moveTimeout);
                m_movementStart = 0;
            }
            isStanding = 1;
        }
    } else if (m_movementStart) {
        m_movementStart = 0;
        sensorPhalanx()->trace(6, g_moveOff);
    }
    return isStanding;
}

void CGyroKalman::processSamples()
{
    if (m_isStanding || m_sampleCount >= sampleCapacity) {
        do
            processSample();
        while (m_isStanding && m_sampleCount);
        if (!m_isStanding) {
            m_isBiasUsed = 1;
            if (!m_isStandstill)
                addBias(m_gyroOffset);
        }
    }
}

void CGyroKalman::processWithOffset()
{
    if (!m_isStanding) {
        if (m_sampleCount >= sampleCapacity) {
            float rate = takeAngleRate();
            if (absolute(rate) < 0.05585053190588951f) {
                if (m_offsetCount == 0) {
                    m_offsetCount = 1;
                    m_measuredOffset = rate;
                } else {
                    if (m_offsetCount <= 9)
                        m_offsetCount++;
                    m_measuredOffset = (m_measuredOffset * m_offsetCount + rate) / (m_offsetCount + 1);
                    if (!m_isStandstill && m_offsetCount > 3)
                        addBias(m_measuredOffset);
                }
            }
        }
    } else {
        if (m_offsetCount > 0) {
            m_offsetCount = 0;
            m_gyroOffset = m_measuredOffset;
            m_isBiasUsed = 1;
        }
        while (m_sampleCount)
            processSample();
    }
}

void CGyroKalman::addMovingSample(const CSample &sample)
{
    if (m_invertedCount > 0 && m_684 > 299)
        m_invertedCount--;
    m_samples[m_nextSample] = sample;
    m_nextSample = (m_nextSample + 1) % sampleCapacity;
    if (m_sampleCount < sampleCapacity)
        m_sampleCount++;
    m_isStanding = sensorPhalanx()->m_standstill.isActive() == 0 || m_isStandstill;
    sensorPhalanx()->m_standstill.countDown();
    if (!m_isStanding && sensorPhalanx()->m_gps.hasFix() && sensorPhalanx()->m_gps.metresPerSecond() > 4)
        m_isStanding = 1;
    if (m_isStanding && m_standstillCount < standstillLimit)
        m_standstillCount = standstillLimit;
    else if (!m_isStanding && m_standstillCount > 0)
        m_standstillCount--;
    m_isStanding = m_standstillCount > 0;
    m_isStanding = checkMovement(m_isStanding);
    if (!m_isStanding) {
        if (!m_isCounted) {
            m_movementCount++;
            m_isCounted = 1;
        }
    } else {
        m_isCounted = 0;
    }
    if (isOffsetMeasured)
        processWithOffset();
    else
        processSamples();
    sensorPhalanx()->onGyroOffset(m_gyroOffset);
}

void CGyroKalman::addGyro(const CSensorGyroTelegram *telegram)
{
    int amount = telegram->m_angle - m_lastTelegram.m_angle;
    unsigned short periods = telegram->m_period - m_lastTelegram.m_period;
    m_lastTelegram = *telegram;
    if (m_1732) {
        if (periods)
            goto process;
    }
    m_1732 = 1;
    return;
process:
    int divisor = periods * 323;
    int total = m_1748 + amount;
    m_1752 -= total / divisor;
    m_1748 = (short)(total % divisor);
    m_1754++;
    sensorPhalanx()->onGyroSample(m_1752, telegram->m_time);
    CSample sample(telegram->m_time, m_1754, m_1752);
    if (sensorPhalanx()->m_wheel.updateCount() > 1)
        addMovingSample(sample);
    else
        addSample(sample);
}
