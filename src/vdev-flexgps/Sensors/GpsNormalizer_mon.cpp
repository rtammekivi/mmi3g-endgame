#include "navlibs.h"

unsigned short getU16(const void *p);

namespace Sensors {

inline void GpsNormalizer::checkFrameLength(const UbxFrame *f)
{
    int n = f->len;
    int i = 40;
    for (;;) {
        if (n < i)
            break;
        i += 30;
    }
}

void GpsNormalizer::handleMonHw(const UbxFrame *const f)
{
    static const GpsAntStatus antStatus[5] = {
        (GpsAntStatus)0, (GpsAntStatus)0, (GpsAntStatus)1, (GpsAntStatus)3, (GpsAntStatus)2
    };
    UbxMonHW msg(f->payload, f->len);
    m_data.m_status = GPS_ANT_NONE;
    switch (msg.getData()[21]) {
    case 0:
        m_data.m_status = (GpsAntStatus)4;
        break;
    case 1:
    case 2:
        if (msg.getData()[20] <= 4)
            m_data.m_status = antStatus[msg.getData()[20]];
        break;
    }
    m_data.m_x1aa = getU16(msg.getData() + 16);
    m_data.m_x1ac = getU16(msg.getData() + 18) * 1000 / 8191;
}

void GpsNormalizer::handleMon(const UbxFrame *f)
{
    switch (f->id) {
    case 4:
        checkFrameLength(f);
        break;
    case 9:
        handleMonHw(f);
        break;
    }
}

}
