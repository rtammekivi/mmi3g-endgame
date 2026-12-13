#include <stdio.h>
#include <string.h>
#include "navlibs.h"
#include "navlibs-util/parser.h"

extern const char s_08086194[];

namespace Sensors {

int nmeaChecksumInt(const char *s, int type, int ver) __asm__("FUN_08054280");

inline void GpsNormalizer::sendNmea(const char *s)
{
    char buf[132];
    if (s != 0) {
        int cs = nmeaChecksumInt(s, m_type, m_version);
        if (strlen(s) <= 120) {
            int n = sprintf(buf, s_08086194, s, cs);
            if (GpsConfigurator::s_tx != 0)
                GpsConfigurator::s_tx(buf, n);
        }
    }
}

inline void GpsNormalizer::setTime(int quality, int time)
{
    if ((m_prevQuality > 15 || m_quality > 15) && quality <= 15) {
        if (m_badCount++ > 15)
            m_prevQuality = 0;
        return;
    }
    m_badCount = 0;
    if (time != 0 && m_data.m_time != time) {
        m_data.m_timeQuality = m_x1d6;
        m_data.m_time = time;
        m_prevQuality = m_quality;
    }
    m_quality = quality;
}

void GpsNormalizer::parseAntenna(Parser *p)
{
    p->setDelims(", ");
    p->setSkip(0);
    p->skipToken();
    p->skipToken();
    setTime(8, 0);
    if (p->expect("V")) {
        short v = (short)(p->floatValue() * 100.0f);
        m_data.m_x0 = v;
        m_version = v;
        m_data.m_x4 = m_type;
        m_data.m_status = 0;
        if (p->expect("ANTENNA ")) {
            if (p->expect("OK"))
                m_data.m_status = 1;
            else if (p->expect("SHORTED"))
                m_data.m_status = 3;
            else if (p->expect("OPEN"))
                m_data.m_status = 2;
        } else if (p->expect("NO POWER")) {
            m_data.m_status = 4;
        }
    }
}

void GpsNormalizer::sendFormat()
{
    if (m_version >= 200 && m_version <= 9999 && m_x1ec != 0 && m_x1f0 != m_x1ec && (m_type >= 1 && m_type <= 3)) {
        switch (m_x1f0) {
        case 4:
            sendNmea("$PNEWFORMAT0");
            break;
        case 1:
            sendNmea("$PNEWFORMAT1");
            break;
        case 2:
            if (m_x1ec != 1 && m_x1ec != 2)
                sendNmea("$PNEWFORMAT1");
            if ((m_version >= 218 && m_version <= 299) || m_version > 400)
                sendNmea("$PDEBUGON");
            break;
        }
    }
}

}
