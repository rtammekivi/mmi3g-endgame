#include "navlibs.h"

unsigned short getU16(const void *p);

namespace Sensors {

void GpsNormalizer::handleMonHw(const UbxFrame *f)
{
    static const int antStatus[5] = {0, 0, 1, 3, 2};
    UbxMonHW msg(f->payload, f->len);
    m_data.m_status = 0;
    switch (msg.getData()[21]) {
    case 0:
        m_data.m_status = 4;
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

}
