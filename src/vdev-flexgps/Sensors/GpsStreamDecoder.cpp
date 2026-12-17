#include <string.h>
#include "navlibs.h"

namespace Sensors {

void GpsStreamDecoder::decode(unsigned char c)
{
    switch (m_state) {
    case 0:
        if (m_plainMode != 0) {
            if (m_plainLen <= 0x107) {
                m_plain[m_plainLen++] = c;
            } else {
                m_x228++;
                if (m_on)
                    otherReceived(1, &c, 1);
            }
        } else if (c == '$') {
            m_state = 1;
            m_time = getTime();
            m_plainLen = 0;
            if (m_on)
                otherReceived(0, &c, 1);
        } else if (c == 0xb5) {
            m_state = 3;
            m_frame.time = getTime();
            m_plainLen = 0;
            if (m_on)
                otherReceived(0, &c, 1);
        } else {
            m_x228++;
            if (m_on)
                otherReceived(1, &c, 1);
        }
        break;
    case 1:
        if (c == '\r' || c == '\n' || m_plainLen > 0x106 || c <= 31 || (signed char)c < 0 || c == '$') {
            if (m_plainLen != 0) {
                m_plain[m_plainLen] = 0;
                m_plainLen++;
                nmeaReceived(m_time, (const char *)m_plain, m_plainLen);
                m_x08 = getTime();
            } else {
                m_x228++;
            }
            if (c == '\r') {
                m_state = 2;
            } else if (c == '$') {
                m_state = 1;
                m_time = getTime();
                m_plainLen = 0;
                if (m_on)
                    otherReceived(0, &c, 1);
            } else {
                m_state = 0;
            }
        } else {
            m_plain[m_plainLen++] = c;
        }
        break;
    case 2:
        m_x228++;
        m_state = 0;
        break;
    case 3:
        if (c == 'b') {
            m_state = 4;
            if (m_on)
                otherReceived(0, &c, 1);
        } else {
            m_state = 0;
            if (m_on)
                otherReceived(1, &c, 1);
        }
        break;
    case 4:
        m_frame.cls = c;
        m_state = 5;
        break;
    case 5:
        m_frame.id = c;
        m_state = 6;
        break;
    case 6:
        m_frame.len = c;
        m_state = 7;
        break;
    case 7:
        m_frame.len |= c << 8;
        if (m_frame.len == 0) {
            m_state = 9;
        } else if (frameLengthOk()) {
            m_state = 8;
        } else {
            m_state = 0;
            m_x228 += 6;
            if (m_on)
                otherReceived(3, (const unsigned char *)&m_frame, 6);
        }
        break;
    case 8:
        if (m_plainLen <= 0xff) {
            m_frame.payload[m_plainLen] = c;
        } else {
            m_x224++;
            if (m_on)
                otherReceived(2, &c, 1);
        }
        m_plainLen++;
        if (m_plainLen >= m_frame.len)
            m_state = 9;
        break;
    case 9:
        m_frame.ckA = c;
        m_state = 10;
        break;
    case 10:
        m_frame.ckB = c;
        ubxReceived((int)&m_frame);
        m_x08 = getTime();
        m_state = 0;
        break;
    }
}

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
