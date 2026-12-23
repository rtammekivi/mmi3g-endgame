/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -fno-builtin -Isrc/MMI3GApplication/isdb */
/* asmtree-syms: _ZN14CISLitLocationC1Ev=0x0822c3c6 _ZN14CLwtPoiPendingC1Ev=0x08f2c444 _ZN14CLwtPoiPendingC1ERK18CLwtPoiResultEntry=0x08f2c554 memcpy=0x08049910 __movstrSI12_i4=0x0804d180 */
#include "CLwtPoiPendingSet.h"

extern "C" void *memcpy(void *target, const void *source, unsigned size);

CLwtPoiPending::CLwtPoiPending() : m_position(lwtNoPosition), m_index(0), m_language(0)
{
}

CLwtPoiPending::CLwtPoiPending(const CLwtPoiResultEntry &entry)
    : m_location(entry.getLocation()), m_position(entry.m_position), m_index(entry.m_index), m_language(entry.m_language)
{
}

CLwtPoiPending &CLwtPoiPending::operator=(const CLwtPoiPending &other)
{
    if (this != &other) {
        memcpy(&m_location, &other.m_location, 6);
        m_position = other.m_position;
        m_index = other.m_index;
        m_language = other.m_language;
    }
    return *this;
}

int CLwtPoiPending::operator==(const CLwtPoiPending &other) const
{
    return m_location.m_block == other.m_location.m_block && (unsigned short)m_location.m_index == (unsigned short)other.m_location.m_index;
}

int CLwtPoiPending::operator<(const CLwtPoiPending &other) const
{
    if (m_location.m_block == other.m_location.m_block)
        return (unsigned short)m_location.m_index < (unsigned short)other.m_location.m_index;
    return m_location.m_block < other.m_location.m_block;
}
