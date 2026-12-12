#include <string.h>
#include "navlibs.h"

namespace Sensors {

GpsStreamDecoder::GpsStreamDecoder()
{
    m_state = 0;
    m_x08 = 0;
    m_time = 0;
    m_plainLen = 0;
    memset(&m_frame, 0, sizeof(m_frame));
    memset(m_plain, 0, sizeof(m_plain));
    m_x224 = 0;
    m_x228 = 0;
    m_on = 0;
    m_plainMode = 0;
}

int GpsStreamDecoder::frameLengthOk()
{
    if (m_frame.len > 399)
        return 0;
    return 1;
}

int GpsStreamDecoder::getPlainData(unsigned short *data)
{
    *data = m_plainLen;
    return (int)m_plain;
}

void GpsStreamDecoder::setPlainMode(int on)
{
    m_state = 0;
    m_plainMode = on;
    m_plainLen = 0;
    m_time = getTime();
}

void GpsStreamDecoder::reset()
{
    m_state = 0;
}

}
