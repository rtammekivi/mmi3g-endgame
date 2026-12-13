#include <string.h>
#include "navlibs.h"

namespace Sensors {


bool GpsNormalizer::getData(GpsData *out)
{
    bool ok = false;
    if (m_prevQuality != 0 && m_prevQuality == m_quality) {
    if (m_data.m_x20 == 0)
        return false;
    *out = m_data;
    int v = out->m_x0;
    if (v == 0) {
        if (m_version == 0) {
            if (m_type == 4)
                m_version = 300;
            else if (m_type == 5)
                m_version = 500;
            else if (m_type == 0)
                m_version = 10100;
        }
        v = m_version;
        out->m_x0 = v;
    }
    if (m_type == 0 && (m_x1ec == 1 || m_x1ec == 2)) {
        if (m_version >= 100 && m_version <= 199)
            m_type = 1;
        else if (m_version >= 200 && m_version <= 398)
            m_type = 2;
        else if (m_version >= 400 && m_version <= 499)
            m_type = 3;
    }
    if (v > 0)
        m_version = v;
    memset(&m_data, 0, sizeof m_data);
    for (unsigned int i = 0; i < 16; i++)
        m_data.m_snr[i] = 0;
    memset(&m_sats, 0, sizeof m_sats);
    m_data.m_x0 = m_version;
    m_data.m_x4 = m_type;
    m_data.m_status = out->m_status;
    sendFormat();
    if (out->m_satValid != 0) {
        if (out->m_satCount == 0)
            out->m_satCount = out->m_x2c;
        int max = 0;
        for (int i = 0; i < out->m_satCount; i++) {
            if (out->m_elevation[i] > max)
                max = out->m_elevation[i];
        }
        m_x1f8 = (m_x1f8 * m_x1fc + max) / (m_x1fc + 1);
        if (m_x1fc < 10)
            m_x1fc++;
        if (m_x1f8 >= 47.0f) {
            out->m_x54 = 4;
        } else if (m_x1f8 >= 45.0f) {
            out->m_x54 = 3;
        } else if (m_x1f8 >= 5.0f) {
            out->m_x54 = 2;
        } else {
            out->m_x54 = 1;
            m_x1fc = 0;
        }
    } else {
        out->m_x54 = 0;
        m_x1fc = 0;
    }
    ok = m_flags == 63;
    if (!ok && m_dbg != 0)
        m_dbg->print(3, "GpsNormalizer: Completion Flags: 0x%X", m_flags);
    m_flags = 0;
    }
    return ok;
}

}
