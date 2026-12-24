/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fcheck-new -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-omit-frame-pointer */
/* asmtree-syms: __fpscr_values=0x09a61230 __sdivsi3_i4=0x08048e3c */
#include "CSensorPhalanx.h"

enum { DEFAULT_PERIOD = 50, MAX_PERIOD = 1000, JITTER_LIMIT = 9 };

extern unsigned short isJitterCorrected __asm__("d_09a5f9ee");
extern unsigned short isStartEstimated __asm__("d_09a5f9f4");
extern const char formatJitterNegative[] __asm__("s_09a1aaa4");

static inline int hasPeriod(int period, const unsigned short *time)
{
    return period && time;
}

void CSensorWheel::correctJitter(unsigned short *time)
{
    if (m_jitterCount > JITTER_LIMIT && hasPeriod(isJitterCorrected, time)) {
        short lapse = *time - m_time;
        if (lapse <= 0) {
            int limit = -isJitterCorrected;
            if (lapse < limit * 2)
                sensorPhalanx()->trace(TRACE_IMPORTANT, formatJitterNegative, lapse / 100.0f);
            else
                *time = m_time;
        } else if (lapse <= isJitterCorrected) {
            *time = m_time + isJitterCorrected;
        } else {
            *time = m_time + lapse / isJitterCorrected * isJitterCorrected;
        }
    }
}

void CSensorWheel::update(const CSensorWheelData &data, CSensorWheelMotion &motion)
{
    sensorPhalanx()->onWheelSample(data.m_count1, data.m_time);
    motion.invalidate();
    if (checkCount(data))
        return;
    unsigned short lapse = 0;
    unsigned short time = data.m_time;
    if (m_updateCount == 0 && m_time == 0 && isStartEstimated) {
        m_time = time > DEFAULT_PERIOD ? time - DEFAULT_PERIOD : 1;
        m_updateCount = 2;
    }
    if (m_updateCount > 1) {
        lapse = time - m_time;
        if (lapse > MAX_PERIOD)
            sensorPhalanx()->m_calibration.setWheelGap(lapse / 100.0f);
        correctJitter(&time);
        m_period = (unsigned short)(time - m_time);
        if (!addCounts(data.m_count1, data.m_count2, data.m_count3, data.m_count4))
            return;
    }
    m_oldCount1 = m_lastCount1;
    m_oldCount2 = m_lastCount2;
    m_oldCount3 = m_lastCount3;
    m_oldCount4 = m_lastCount4;
    m_oldTime = m_lastTime;
    m_lastCount1 = m_count1;
    m_lastCount2 = m_count2;
    m_lastCount3 = m_count3;
    m_lastCount4 = m_count4;
    m_lastTime = m_time;
    m_count1 = data.m_count1;
    m_count2 = data.m_count2;
    m_count3 = data.m_count3;
    m_count4 = data.m_count4;
    m_time = time;
    if (lapse > MAX_PERIOD)
        return;
    int isValid = checkWheels();
    if (isValid && m_updateCount > 1)
        motion.add(period(), distance(), axisDifference());
    restore(isValid, motion);
}
