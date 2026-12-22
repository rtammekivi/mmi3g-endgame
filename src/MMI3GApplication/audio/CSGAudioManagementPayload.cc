/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN25CSGAudioManagementPayloadC1ERKS_=0x08392034 _ZN26CAudioManagementAttribute7C1Ev=0x0838ea70 _ZN26CAudioManagementAttribute0C1Ev=0x0838e898 _ZN26CAudioManagementAttribute1C1Ev=0x0838e8e8 _ZN26CAudioManagementAttribute2C1Ev=0x0838e938 _ZN26CAudioManagementAttribute3C1Ev=0x0838e988 _ZN26CAudioManagementAttribute4C1Ev=0x0838e9d8 _ZN26CAudioManagementAttribute6C1Ev=0x0838ea28 _ZN26CAudioManagementAttribute8C1Ev=0x0838ee38 */
#include "CSGAudioManagementPayload.h"

CSGAudioManagementPayload::CSGAudioManagementPayload(const CSGAudioManagementPayload &other)
{
    m_attribute5 = other.m_attribute5;
    m_attribute7 = other.m_attribute7;
    m_attribute0 = other.m_attribute0;
    m_attribute1 = other.m_attribute1;
    m_attribute2 = other.m_attribute2;
    m_attribute3 = other.m_attribute3;
    m_attribute4 = other.m_attribute4;
    m_attribute6 = other.m_attribute6;
    m_attribute8 = other.m_attribute8;
    m_connection = other.m_connection;
    m_connected = other.m_connected;
    m_active = other.m_active;
    m_muted = other.m_muted;
    m_result = other.m_result;
    m_available = other.m_available;
    m_volume = other.m_volume;
}
