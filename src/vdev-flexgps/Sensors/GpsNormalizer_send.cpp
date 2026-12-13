#include "navlibs.h"

namespace Sensors {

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

}
