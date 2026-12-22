/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN15CSGSoundPayloadC1ERKS_=0x08396b6c _ZN16CSoundAttribute0C1Ev=0x08392b60 _ZN16CSoundAttribute1C1Ev=0x08392b28 _ZN16CSoundAttribute3C1Ev=0x08392c8c _ZN11CSoundLevelC1Ev=0x08392cc4 _ZN17CSoundAttribute12C1Ev=0x08392d08 _ZN11CSoundRangeC1Ev=0x08392bb6 _ZN11CSoundTableC1Ev=0x08392c04 _ZN17CSoundAttribute15C1Ev=0x08392c48 */
#include "CSGSoundPayload.h"

CSGSoundPayload::CSGSoundPayload(const CSGSoundPayload &other)
{
    m_attribute0 = other.m_attribute0;
    m_attribute1 = other.m_attribute1;
    m_attribute3 = other.m_attribute3;
    m_attribute4 = other.m_attribute4;
    m_attribute5 = other.m_attribute5;
    m_attribute6 = other.m_attribute6;
    m_attribute7 = other.m_attribute7;
    m_attribute8 = other.m_attribute8;
    m_attribute9 = other.m_attribute9;
    m_attribute10 = other.m_attribute10;
    m_attribute20 = other.m_attribute20;
    m_attribute11 = other.m_attribute11;
    m_attribute12 = other.m_attribute12;
    m_attribute13 = other.m_attribute13;
    m_attribute2 = other.m_attribute2;
    m_attribute14 = other.m_attribute14;
    m_attribute15 = other.m_attribute15;
    m_attribute16 = other.m_attribute16;
    m_attribute17 = other.m_attribute17;
    m_attribute18 = other.m_attribute18;
    m_attribute19 = other.m_attribute19;
    m_attribute21 = other.m_attribute21;
    m_name0 = other.m_name0;
    m_name1 = other.m_name1;
    m_name2 = other.m_name2;
    m_name3 = other.m_name3;
    m_name4 = other.m_name4;
    m_sink = other.m_sink;
    m_source = other.m_source;
    m_level0 = other.m_level0;
    m_level1 = other.m_level1;
    m_level2 = other.m_level2;
    m_level3 = other.m_level3;
}
