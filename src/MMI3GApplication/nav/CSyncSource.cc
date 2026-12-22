/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN11CSyncSourceC1Ev=0x081c3c40 _ZN11CSyncSourceC1ERK9CHBStringiS2_ihh=0x081c3bcc */
#include "CNavDeviceSourceSinkCtrl.h"

extern const char noName[] __asm__("s_0940cfd0");

CSyncSource::CSyncSource()
{
    m_name = noName;
    m_kind = 0;
    m_sink = noName;
    m_channel = 255;
    m_active = 0;
    m_locked = 0;
}

CSyncSource::CSyncSource(const CHBString &name, const int kind, const CHBString &sink, const int channel, const unsigned char active, const unsigned char locked)
{
    m_name = name;
    m_kind = kind;
    m_sink = sink;
    m_channel = channel;
    m_active = active;
    m_locked = locked;
}

CSyncSource &CSyncSource::operator=(const CSyncSource &other)
{
    m_name = other.m_name;
    m_kind = other.m_kind;
    m_sink = other.m_sink;
    m_channel = other.m_channel;
    m_active = other.m_active;
    m_locked = other.m_locked;
    return *this;
}
