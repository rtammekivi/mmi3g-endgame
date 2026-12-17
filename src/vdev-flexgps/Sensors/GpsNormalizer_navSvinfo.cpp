#include <stdlib.h>
#include "navlibs.h"

long getLong(const void *p);
unsigned short getU16(const void *p);

namespace Sensors {

int compareDesc(const void *a, const void *b) __asm__("FUN_080541a0");

inline void GpsNormalizer::setTime(int quality, int time)
{
    if ((m_prevQuality > 15 || m_quality > 15) && quality <= 15) {
        if (m_badCount++ > 15)
            m_prevQuality = GPS_TQ_NONE;
        return;
    }
    m_badCount = 0;
    if (time != 0 && m_data.m_time != time) {
        m_data.m_timeQuality = m_x1d6;
        m_data.m_time = time;
        m_prevQuality = m_quality;
    }
    m_quality = (GpsTimeQuality)quality;
}

inline int GpsNormalizer::median(int *a, int n)
{
    if (n <= 0 || a == 0)
        return 0;
    qsort(a, n, 4, compareDesc);
    if (n <= 6)
        return a[0];
    if (n <= 8)
        return a[1];
    if (n <= 10)
        return a[2];
    return a[3];
}

static inline unsigned char getU8(const unsigned char *p)
{
    return *p;
}

static inline long getITOW(UbxNavSVINFO &m)
{
    return getLong(m.getData());
}

static inline unsigned char getNumCh(UbxNavSVINFO &m)
{
    return getU8(m.getData() + 4);
}

static inline unsigned char getSvid(UbxNavSVINFO &m, int i)
{
    return getU8(m.getData() + 12 * i + 9);
}

static inline unsigned char getFlags(UbxNavSVINFO &m, int i)
{
    return getU8(m.getData() + 12 * i + 10);
}

static inline short getQuality(UbxNavSVINFO &m, int i)
{
    return getU8(m.getData() + 12 * i + 11);
}

static inline unsigned char getCno(UbxNavSVINFO &m, int i)
{
    return getU8(m.getData() + 12 * i + 12);
}

static inline unsigned char getElev(UbxNavSVINFO &m, int i)
{
    return getU8(m.getData() + 12 * i + 13);
}

static inline unsigned short getAzim(UbxNavSVINFO &m, int i)
{
    return getU16(m.getData() + 12 * i + 14);
}

static inline long getPrRes(UbxNavSVINFO &m, int i)
{
    return getLong(m.getData() + 12 * i + 16);
}

void GpsNormalizer::navSvinfo(const UbxFrame *const f)
{
    UbxNavSVINFO msg(f->payload, f->len);
    int res[16];
    setTime(21, getITOW(msg));
    m_data.m_satValid = 1;
    m_data.m_resValid = 1;
    m_data.m_resMode = 0;
    m_data.m_satCount = getNumCh(msg);
    m_data.m_x2a = 0;
    m_data.m_x2c = 0;
    m_data.m_satQ3 = 0;
    m_data.m_satQ4 = 0;
    m_data.m_satQ5 = 0;
    m_data.m_satQ7 = 0;
    for (int i = 0; i < getNumCh(msg); i++) {
        if (i > 15)
            break;
        m_data.m_x8a[i] = getElev(msg, i);
        m_data.m_xaa[i] = getAzim(msg, i);
        m_data.m_elevation[i] = getCno(msg, i);
        m_data.m_used[i] = getFlags(msg, i);
        m_data.m_prn[i] = getSvid(msg, i);
        m_data.m_residual[i] = getPrRes(msg, i) / 100;
        if (m_data.m_x8a[i] > 90 || m_data.m_x8a[i] < 0 || m_data.m_xaa[i] > 359 || m_data.m_xaa[i] < 0)
            m_data.m_used[i] |= 0x80;
        if (getQuality(msg, i) > 0)
            m_data.m_x2a++;
        if (getQuality(msg, i) > 2)
            m_data.m_satQ3++;
        if (getQuality(msg, i) > 3)
            m_data.m_satQ4++;
        if (getQuality(msg, i) > 4)
            m_data.m_satQ5++;
        if (getQuality(msg, i) == 7)
            m_data.m_satQ7++;
        if (m_data.m_used[i] & 1) {
            if (m_data.m_used[i] & 8) {
                res[m_data.m_x2c] = abs(m_data.m_residual[i]);
                m_data.m_resMode += res[m_data.m_x2c];
            } else {
                res[m_data.m_x2c] = 0;
            }
            m_data.m_x2c++;
        }
    }
    m_data.m_resMax = median(res, m_data.m_x2c);
    if (m_data.m_x2c != 0)
        m_data.m_resMode /= m_data.m_x2c;
    m_flags |= 32;
}

}
