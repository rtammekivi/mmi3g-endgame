/* cflags: -O2 -fno-gcse -frename-registers -fno-regmove -fno-align-jumps -fno-align-functions -fno-strict-aliasing -fno-zero-initialized-in-bss -fno-exceptions -fno-rtti -fno-builtin -fno-rerun-cse-after-loop -funswitch-loops -fweb */
#include <stdlib.h>
#include <string.h>
#include "../CIFFDataBlock.h"
#include "../GpsCheck.h"
#include "../SenTrace.h"

struct CGpsHolder {
    char pad[0x204];
    long m204;
    long m208;
    long m20c;
    long m210;
    long m214;
    long m218;
    long m21c;
    long m220;
    long m224;
    long m228;
};

void CGpsCheck::Init()
{
    register int m1 __asm__ ("r9") = -1;
    memset(m204, 0, sizeof(m204));
    ((CGpsHolder *)this)->m228 = m1;
    memset(&mGps, 0, sizeof(mGps));
    register int zero __asm__ ("r1") = 0;
    m1c4 = zero;
    m1cc = zero;
    mHeightCount = zero;
    mJumpTime = zero;
    mGps.m_x0 = m1;
    mValid = zero;
    mCount = zero;
    mUsed = zero;
    mNew = zero;
    mJumpEndTime = zero;
    mLastHeight = -250000;
    mJumps = zero;
    mJumpHeight = zero;
    mJumpEnd = zero;
    m1f4 = zero;
    m1f8 = zero;
    m1fc = zero;
    m200 = zero;
    m23c = zero;
    m240 = zero;
    m244 = zero;
    m248 = zero;
    m24c = zero;
}


void CGpsCheck::Reset()
{
    if (mGps.m_x8 > 1)
        mGps.m_x8 = 1;
    register int zero __asm__ ("r6") = 0;
    mGps.m_x48 = zero;
    mGps.m_x50 = 99;
    mGps.m_x4c = 99;
    mGps.m_x4e = 99;
    mGps.m_x2e = zero;
    mGps.m_gstValid = zero;
    mGps.m_x2a = zero;
    mGps.m_resValid = zero;
    mGps.m_x40 = zero;
    mGps.m_x34 = zero;
    mGps.m_x30 = zero;
    mGps.m_x38 = zero;
    mGps.m_x3c = zero;
    mGps.m_x2c = zero;
    mGps.m_satValid = zero;
    senPhalanx->SetGps(&mGps);
}

void CGpsCheck::Set2(GpsData *src)
{
    register GpsData *g __asm__ ("r10") = src;
    mCount++;
    m1f8 = senPhalanx->Time();
    if (m200 > 0)
        m200--;
    if (mGps.m_x0 <= 499) {
        if (mGps.m_msec == g->m_msec && mGps.m_second == g->m_second && mGps.m_minute == g->m_minute &&
            mGps.m_hour == g->m_hour) {
            if (m1f4 > 2) {
                senTrace(senTracer(), 4, "GPS SAME TIME DETECTED %02d:%02d:%02d, FORCE A GPS RESET", mGps.m_hour,
                         mGps.m_minute, mGps.m_second);
                mGps.m_x8 = 0;
                mGps.m_msec = 0;
                mGps.m_second = 0;
                mGps.m_minute = 0;
                mGps.m_hour = 0;
                mValid = 0;
                gpsWatchdog("SAME TIME, GPS DSP probable down");
                m1f4 = 0;
                return;
            }
            m1f4++;
        } else {
            m1f4 = 0;
        }
    }
    mNew = 1;
    mGps = *g;
    mValid = 0;
    switch (g->m_x8) {
    case 2:
    case 3: {
        GyroKalman *k = wheelKalman();
        float inv = k->LonScaleInv();
        if (inv != 0.0f) {
            unsigned short dt = senPhalanx->mSenTime - mGps.m_timeQuality;
            if (dt <= 149) {
                float d = mGps.m_x40 * dt / 36000.0f;
                if (d != 0.0f) {
                    float h = mGps.m_x48 * 0.0174532924f * 0.1f;
                    float b = d * 57295776.0f * 7.85244438e-08f;
                    float a = b * inv;
                    a *= sinf(h);
                    mGps.m_x34 += (long)(a * 2.0f + 0.5f);
                    b *= cosf(h);
                    mGps.m_x30 += (long)(b * 2.0f + 0.5f);
                }
            }
        }
        m1fc = senPhalanx->Time();
        if (g->m_resValid != 0 && m23c < 10)
            m23c++;
        else if (g->m_resValid == 0 && m23c > 0)
            m23c--;
    }
    case 1:
        mValid = 1;
        mUsed = 0;
        m1c4 = mWheel->mTime;
    }
    if (m240 > 0)
        mGps.m_x0 = m240;
    if (mValid != 0) {
        CheckHeight();
        CheckRanges();
    }
    UpdateTime();
    if (senPhalanx->UseManufacturerCalib())
        Reset();
    senPhalanx->SetGps(&mGps);
}
