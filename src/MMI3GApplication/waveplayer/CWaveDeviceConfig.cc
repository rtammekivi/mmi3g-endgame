/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN9CHBStringC1EPKc=0x08078040 _ZN9CHBStringC1ERKS_=0x08078b38 _ZN9CHBStringD1Ev=0x08077774 _ZN17CWaveDeviceConfigC1Ev=0x085432d4 _ZTV17CWaveDeviceConfig=0x093cb108 */
#include "CGWavePlayerConfig.h"

extern const char s_none[] __asm__("s_09554cc4");

CWaveDeviceConfig::CWaveDeviceConfig()
    : m_resource(s_none), m_channels(0), m_threadName(s_none), m_card(0), m_device(0), m_timeout(0),
      m_timeoutDivisor(0), m_samplerate(0), m_fragmentSize(0), m_fragments(-1), m_buffers(-1)
{
}

CWaveDeviceConfig &CWaveDeviceConfig::operator=(const CWaveDeviceConfig &config)
{
    if (this != &config) {
        m_resource = config.m_resource;
        m_channels = config.m_channels;
        m_threadName = config.m_threadName;
        m_card = config.m_card;
        m_device = config.m_device;
        m_timeout = config.m_timeout;
        m_timeoutDivisor = config.m_timeoutDivisor;
        m_samplerate = config.m_samplerate;
        m_fragmentSize = config.m_fragmentSize;
        m_fragments = config.m_fragments;
        m_buffers = config.m_buffers;
    }
    return *this;
}

CWaveDeviceConfig &CWaveDeviceConfig::operator=(const CWaveDeviceDescription &description)
{
    m_resource = description.m_resource;
    m_threadName = description.m_threadName;
    m_card = description.m_card;
    m_device = description.m_device;
    m_timeout = description.m_timeout;
    m_timeoutDivisor = description.m_timeoutDivisor;
    m_samplerate = description.m_samplerate;
    switch (description.m_format) {
    case WAVE_16_BIT:
        m_channels = 2;
        break;
    case WAVE_32_BIT:
        m_channels = 4;
        break;
    default:
        m_channels = 0;
        break;
    }
    m_fragmentSize = description.m_fragmentSize;
    m_fragments = description.m_fragments;
    m_buffers = description.m_buffers;
    return *this;
}
