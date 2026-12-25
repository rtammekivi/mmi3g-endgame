/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 memcpy=0x08049910 absolute=0x08049f68 __sdivsi3_i4=0x08048e3c __movstrSI12_i4=0x0804d180 */
#include "CSensorPhalanx.h"

extern "C" float absolute(float value);

extern unsigned short sampleCapacity __asm__("d_09a5fa00");
extern unsigned short standstillLimit __asm__("d_09a5fa04");
extern unsigned short isOffsetMeasured __asm__("d_09a5f9fc");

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
