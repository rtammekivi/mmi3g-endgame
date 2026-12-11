/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10VolumeInfoC1Ev=0x091aa1aa _ZN10VolumeInfoD1Ev=0x091aa1e0 _ZN9RangeInfoC1Ev=0x091aa270 _ZN9RangeInfoD1Ev=0x091aa2bc */
#include "CHBTrace.h"

extern const CHBTraceInfo traceSoundSettings __asm__("d_09cfb300");
extern const char msgVolumeLevelNotAmp[] __asm__("s_09636a8c");
extern const char msgVolumeLevel[] __asm__("s_09636ae4");
extern const char msgVolumeRange[] __asm__("s_09636e50");

struct CConn {
    int m_id;
};

const char *connectionName(const CConn &conn) __asm__("FUN_087e41e4");
int connectionZone(const CConn *conn) __asm__("FUN_087f25f0");
int connectionLookup(const int &sink, const int &source, CConn &conn) __asm__("FUN_087f2570");

struct VolumeInfo {
    VolumeInfo();
    ~VolumeInfo();
    int connection;
    short volume;
};

struct RangeInfo {
    RangeInfo();
    ~RangeInfo();
    short minRange;
    short maxRange;
};

class CSPHSoundStub {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void updateVolume(const VolumeInfo &info);
    virtual void v14();
    virtual void v15();
    virtual void updateVolumeRange(const RangeInfo &info);
};

struct CSoundSettingsOwner {
    CSPHSoundStub *stub() { return (CSPHSoundStub *)((char *)this + 0xe0); }
};

struct CAMVolumeLevel {
    int sink;
    int source;
    short volume;
};

struct CAMSettingsData {
    char m_0[124];
    short volumeMin;
    short volumeMax;
    char m_80[0x11c - 128];
    CAMVolumeLevel volumeLevel;
};

void avrcpVolumeOwner(char *owner, const short *range);
void avrcpVolumeCar(int conn, int level);

class CPSoundSettingsHandler {
public:
    void statusResponseVolumeLevel() __asm__("FUN_087f052c");
    void volumeRange() __asm__("FUN_087f0e28");

    char m_0[52];
    CAMSettingsData *m_data;
    int m_56;
    CSoundSettingsOwner *m_owner;
    int m_state;
};

void CPSoundSettingsHandler::statusResponseVolumeLevel()
{
    CHBTrace trace(&traceSoundSettings);
    switch (m_state) {
    case 3:
    case 6:
        break;
    default:
        trace.info(msgVolumeLevelNotAmp, m_state);
        return;
    }
    CConn conn;
    conn.m_id = 0;
    CAMVolumeLevel &level = m_data->volumeLevel;
    if (connectionLookup(level.sink, level.source, conn) && !connectionZone(&conn)) {
        if (trace.isEnabled(64))
            trace.debug(msgVolumeLevel, connectionName(conn), level.volume);
        VolumeInfo info;
        info.connection = conn.m_id;
        info.volume = level.volume;
        m_owner->stub()->updateVolume(info);
        avrcpVolumeOwner((char *)m_owner, &m_data->volumeMin);
        avrcpVolumeCar(conn.m_id, level.volume);
    }
}

void CPSoundSettingsHandler::volumeRange()
{
    CHBTrace trace(&traceSoundSettings);
    short &min = m_data->volumeMin;
    short &max = m_data->volumeMax;
    trace.info(msgVolumeRange, min, max);
    RangeInfo info;
    info.minRange = min;
    info.maxRange = max;
    m_owner->stub()->updateVolumeRange(info);
    avrcpVolumeOwner((char *)m_owner, &min);
}
