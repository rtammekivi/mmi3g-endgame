#include <stdio.h>
#include <string.h>
#include "navlibs.h"
#include "navlibs-util/parser.h"

namespace Sensors {

int nmeaChecksumInt(const char *s, int type, int ver) __asm__("_ZN7Sensors12nmeaChecksumEPKcii");

GpsNormalizer::GpsNormalizer() : m_dbg(0), m_sats(), m_satIndex(0), m_x1d6(0), m_quality(GPS_TQ_NONE), m_prevQuality(GPS_TQ_NONE),
    m_flags(0), m_type(GPS_TYPE_NONE), m_version(0), m_x1ec(0), m_x1f0(2), m_badCount(0), m_x1f8(0), m_x1fc(0), m_x200(0)
{
    m_x204 = 0;
    memset(&m_data, 0, sizeof m_data);
    for (unsigned int i = 0; i < 16; i++)
        m_data.m_snr[i] = 0;
    memset(&m_sats, 0, sizeof m_sats);
}

void GpsNormalizer::init()
{
}

void GpsNormalizer::ubxChecksum(const unsigned char *data, short len, unsigned char *a, unsigned char *b)
{
    Sensors::ubxChecksum(data, len, a, b);
}

void GpsNormalizer::sendUbx(unsigned char cls, unsigned char id, const void *data, short len)
{
    char buf[200];
    int n = ubxPack(buf, 200, cls, id, (const unsigned char *)data, len);
    if (GpsConfigurator::s_tx != 0)
        GpsConfigurator::s_tx(buf, n);
}

void GpsNormalizer::pollUbx(unsigned char cls, unsigned char id)
{
    char buf[200];
    int n = ubxPack(buf, 200, cls, id, 0, 0);
    if (GpsConfigurator::s_tx != 0)
        GpsConfigurator::s_tx(buf, n);
}

unsigned char GpsNormalizer::checksum(const char *s)
{
    return nmeaChecksum(s, m_type, m_version);
}

void GpsNormalizer::sendNmea(const char *s)
{
    char buf[132];
    if (s != 0) {
        int cs = nmeaChecksumInt(s, m_type, m_version);
        if (strlen(s) <= 120) {
            int n = sprintf(buf, "%s*%02X\r\n", s, cs);
            if (GpsConfigurator::s_tx != 0)
                GpsConfigurator::s_tx(buf, n);
        }
    }
}

void GpsNormalizer::setTime(int quality, int time)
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

void GpsNormalizer::parseTime(int quality, Parser *p)
{
    short h = p->dec(2);
    short m = p->dec(2);
    float s = p->floatValue();
    short sec = (short)s;
    short ms = (short)((s - sec) * 1000.0f);
    setTime(quality, sec * 1000 + m * 60000 + ms + h * 3600000);
    m_data.m_hour = h;
    m_data.m_minute = m;
    m_data.m_second = sec;
    m_data.m_msec = ms;
    m_flags |= 1;
}

}
