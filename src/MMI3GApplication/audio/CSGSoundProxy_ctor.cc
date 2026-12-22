/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN13CSGSoundProxyC1Eii=0x08395af4 _ZTV13CSGSoundProxy=0x094e7908 _ZN9CHBClientC2EiiiPKvPiS2_=0x080936c8 _ZN16CSoundAttribute0C1Ev=0x08392b60 _ZN16CSoundAttribute1C1Ev=0x08392b28 _ZN16CSoundAttribute3C1Ev=0x08392c8c _ZN11CSoundLevelC1Ev=0x08392cc4 _ZN17CSoundAttribute12C1Ev=0x08392d08 _ZN11CSoundRangeC1Ev=0x08392bb6 _ZN11CSoundTableC1Ev=0x08392c04 _ZN17CSoundAttribute15C1Ev=0x08392c48 */
#include "CSGSoundPayload.h"

const void *soundInterfaceVersion() __asm__("FUN_08395a98");

class CHBClient {
public:
    CHBClient(int owner, int address, int id, const void *version, int *requests, int *responses);
    virtual ~CHBClient();

private:
    int m_4[24];
};

class CSGSoundProxy : public CHBClient {
public:
    CSGSoundProxy(int owner, int address);
    virtual ~CSGSoundProxy();

private:
    CSoundAttribute0 m_attribute0;
    CSoundAttribute1 m_attribute1;
    CSoundAttribute3 m_attribute3;
    CSoundLevel m_attribute4;
    CSoundLevel m_attribute5;
    CSoundLevel m_attribute6;
    CSoundLevel m_attribute7;
    CSoundLevel m_attribute8;
    CSoundLevel m_attribute9;
    CSoundLevel m_attribute10;
    CSoundLevel m_attribute20;
    CSoundLevel m_attribute11;
    CSoundAttribute12 m_attribute12;
    int m_attribute13;
    CSoundRange m_attribute2;
    CSoundTable m_attribute14;
    CSoundAttribute15 m_attribute15;
    CSoundRange m_attribute16;
    CSoundTable m_attribute17;
    CSoundRange m_attribute18;
    CSoundRange m_attribute19;
    CSoundTable m_attribute21;
    int m_attributeStates[22];
    int m_requestStates[11];
    CHBString m_name0;
    CHBString m_name1;
    CHBString m_name2;
    CHBString m_name3;
    CHBString m_name4;
    int m_sink;
    int m_source;
    CSoundLevel m_level0;
    CSoundLevel m_level1;
    CSoundLevel m_level2;
    CSoundLevel m_level3;
};

CSGSoundProxy::CSGSoundProxy(int owner, int address)
    : CHBClient(owner, address, 54, soundInterfaceVersion(), m_attributeStates, m_requestStates)
{
}
