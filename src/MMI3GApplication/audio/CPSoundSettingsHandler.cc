/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN10VolumeInfoC1Ev=0x091aa1aa _ZN10VolumeInfoD1Ev=0x091aa1e0 _ZN9RangeInfoC1Ev=0x091aa270 _ZN9RangeInfoD1Ev=0x091aa2bc _ZN9FaderInfoC1Ev=0x091aa09a _ZN9FaderInfoD1Ev=0x091aa0d0 _ZN11BalanceInfoC1Ev=0x091aa056 _ZN11BalanceInfoD1Ev=0x091aa08c _ZN8BassInfoC1Ev=0x091aa012 _ZN8BassInfoD1Ev=0x091aa048 _ZN10TrebleInfoC1Ev=0x091a9fce _ZN10TrebleInfoD1Ev=0x091aa004 _ZN19InputGainOffsetInfoC1Ev=0x091aa22c _ZN19InputGainOffsetInfoD1Ev=0x091aa262 _ZN14AudioPilotInfoC1Ev=0x091aa122 _ZN14AudioPilotInfoD1Ev=0x091aa158 _ZN12SoundSetInfoC1Ev=0x091aa1ee _ZN12SoundSetInfoD1Ev=0x091aa21e _ZN13SubwooferInfoC1Ev=0x091aa0de _ZN13SubwooferInfoD1Ev=0x091aa114 _ZN17SurroundLevelInfoC1Ev=0x091aa166 _ZN17SurroundLevelInfoD1Ev=0x091aa19c _ZN14RespVolumeInfoC1Ev=0x091a9f76 _ZN14RespVolumeInfoD1Ev=0x091a9fc0 _ZN9LowerInfoC1Ev=0x091a9f28 _ZN9LowerInfoD1Ev=0x091a9f68 _ZN18CHBClient_08391a80C2Ev=0x08391a80 _ZN18CHBClient_08391a80D2Ev=0x08391aa4 _ZN18CHBClient_083967d0C2Ev=0x083967d0 _ZN18CHBClient_083967d0D2Ev=0x083967f4 _ZN18CHBClient_0871a370C2Ev=0x0871a370 _ZN18CHBClient_0871a370D2Ev=0x0871a394 _ZN22CPSoundSettingsHandlerC1EP19CSoundSettingsOwner=0x087ef338 _ZN22CPSoundSettingsHandlerD1Ev=0x087ef534 _ZN22CPSoundSettingsHandlerD0Ev=0x087ef5c8 _ZTV22CPSoundSettingsHandler=0x09635bb8 _ZdlPv=0x0807e414 _ZN15CPersistentDataC1ERKS_=0x084442e8 _ZN15CPersistentDataD1Ev=0x0835cd58 _ZN8SinkInfoC1ERKS_=0x091aa394 _ZN8SinkInfoD1Ev=0x091aa3a8 _ZN16SoundSetListInfoC1Ev=0x091aa2ca _ZN16SoundSetListInfoD1Ev=0x091aa336 */
#pragma interface
#include "CHBTrace.h"

extern const CHBTraceInfo traceSoundSettings __asm__("d_09cfb300");
extern const char msgVolumeLevelNotAmp[] __asm__("s_09636a8c");
extern const char msgVolumeLevel[] __asm__("s_09636ae4");
extern const char msgFaderInfo[] __asm__("s_096365bc");
extern const char msgBalanceInfo[] __asm__("s_096365fc");
extern const char msgBassInfo[] __asm__("s_09636640");
extern const char msgTrebleInfo[] __asm__("s_09636680");
extern const char msgInputGainOffsetInfo[] __asm__("s_096367ac");
extern const char msgAudioPilotNotAmp[] __asm__("s_096367f4");
extern const char msgAudioPilot[] __asm__("s_09636848");
extern const char msgSoundSetNotAmp[] __asm__("s_09636898");
extern const char msgSoundSet[] __asm__("s_096368ec");
extern const char msgSubwooferNotAmp[] __asm__("s_09636938");
extern const char msgSubwoofer[] __asm__("s_0963698c");
extern const char msgSurroundLevelNotAmp[] __asm__("s_096369dc");
extern const char msgSurroundLevel[] __asm__("s_09636a34");
extern const char msgVolEntNavRange[] __asm__("s_09636b38");
extern const char msgVolEntAPSRange[] __asm__("s_09636b90");
extern const char msgMenuInputGainOffsetRange[] __asm__("s_09636be8");
extern const char msgMenuVolumeRange[] __asm__("s_09636c3c");
extern const CHBTraceInfo traceMutePin __asm__("d_09cfb30c");
extern const char msgMutePinNormal2G[] __asm__("s_0963648c");
extern const char msgMutePinSecurity[] __asm__("s_096364a4");
extern const char msgMutePinNormal[] __asm__("s_096364bc");
extern const char msgSurroundOnOff[] __asm__("s_09636564");
extern const char msgResponseVolumeInfo[] __asm__("s_096364d0");
extern const char msgResponseVolumeNA[] __asm__("s_09636514");
extern const char msgLowerNav[] __asm__("s_096366c4");
extern const char msgLowerAPS[] __asm__("s_09636710");
extern const char msgLowerNA[] __asm__("s_0963675c");
extern const char soundSettingsName[] __asm__("s_09636448");
extern const char persistenceName[] __asm__("s_09636460");
extern const char msgSoundSetListHead[] __asm__("s_09636e90");
extern const char msgSoundSetList[] __asm__("s_09636ebc");
extern const char msgSinkName[] __asm__("s_09636474");
extern const char msgRightHandCar[] __asm__("s_09636f20");
extern const char msgLeftHandCar[] __asm__("s_09636f30");
extern const char msgRegionCode[] __asm__("s_09636f40");
extern const char msgVariantFound[] __asm__("s_09636f58");
extern const short ampRegion2A __asm__("d_09635c02");
extern const short ampRegion2B __asm__("d_09635c00");
extern const short ampRegion34A __asm__("d_09635bfe");
extern const short ampRegion34B __asm__("d_09635bfc");
extern const char msgVolumeRange[] __asm__("s_09636e50");
extern const char msgVolumeLevelRange[] __asm__("s_09636c88");
extern const char msgSurrLevelRange[] __asm__("s_09636ccc");
extern const char msgSubwooferRange[] __asm__("s_09636d10");
extern const char msgFaderRange[] __asm__("s_09636d54");
extern const char msgTrebleRange[] __asm__("s_09636d94");
extern const char msgBassRange[] __asm__("s_09636dd4");
extern const char msgBalanceRange[] __asm__("s_09636e10");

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

struct FaderInfo {
    FaderInfo();
    ~FaderInfo();
    int connection;
    short value;
};

struct BalanceInfo {
    BalanceInfo();
    ~BalanceInfo();
    int connection;
    short value;
};

struct BassInfo {
    BassInfo();
    ~BassInfo();
    int connection;
    short value;
};

struct TrebleInfo {
    TrebleInfo();
    ~TrebleInfo();
    int connection;
    short value;
};

struct InputGainOffsetInfo {
    InputGainOffsetInfo();
    ~InputGainOffsetInfo();
    int connection;
    short value;
};

struct CAMCharLevel {
    int sink;
    int source;
    signed char value;
};

struct CAMShortLevel {
    int sink;
    int source;
    short value;
};

struct AudioPilotInfo {
    AudioPilotInfo();
    ~AudioPilotInfo();
    int connection;
    short value;
};

struct SoundSetInfo {
    SoundSetInfo();
    ~SoundSetInfo();
    int connection;
    int value;
};

struct SubwooferInfo {
    SubwooferInfo();
    ~SubwooferInfo();
    int connection;
    short value;
};

struct SurroundLevelInfo {
    SurroundLevelInfo();
    ~SurroundLevelInfo();
    int connection;
    short value;
};

struct CAMIntLevel {
    int sink;
    int source;
    int value;
};

struct RespVolumeInfo {
    RespVolumeInfo();
    ~RespVolumeInfo();
    int connection;
    short value;
};

struct LowerInfo {
    LowerInfo();
    ~LowerInfo();
    int connection;
    int entType;
    short value;
};

const char *sourceText(int source) __asm__("FUN_083816d8");
const char *sinkText(int sink) __asm__("FUN_08381cb0");
void errorMemoryEntry(int a, int b, int c, unsigned char d, long long e, int g, int h) __asm__("FUN_09027a18");

struct CAMSoundSetList {
    int normal;
    int front;
    int rear;
    int surrFront;
    int surrRear;
    int all;
    int symmetric;
    int driver;
    int m_32;
    int m_36;
    int m_40;
    int m_44;
};

struct SoundSetListInfo {
    SoundSetListInfo();
    ~SoundSetListInfo();
    CAMSoundSetList list;
};

struct SinkInfo {
    SinkInfo(const SinkInfo &info);
    ~SinkInfo();
    int sink;
    int flags[6];
};

class CSPHSoundStub {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void updateLower(const LowerInfo &info);
    virtual void updateVolumeInfo(const RespVolumeInfo &info);
    virtual void updateTreble(const TrebleInfo &info);
    virtual void updateBass(const BassInfo &info);
    virtual void updateBalance(const BalanceInfo &info);
    virtual void updateFader(const FaderInfo &info);
    virtual void updateSubwoofer(const SubwooferInfo &info);
    virtual void updateAudioPilot(const AudioPilotInfo &info);
    virtual void updateSurroundLevel(const SurroundLevelInfo &info);
    virtual void updateVolume(const VolumeInfo &info);
    virtual void updateSoundSet(const SoundSetInfo &info);
    virtual void updateInputGainOffset(const InputGainOffsetInfo &info);
    virtual void updateVolumeRange(const RangeInfo &info);
    virtual void updateTrebleRange(const RangeInfo &info);
    virtual void updateBassRange(const RangeInfo &info);
    virtual void updateBalanceRange(const RangeInfo &info);
    virtual void updateFaderRange(const RangeInfo &info);
    virtual void updateSubwooferRange(const RangeInfo &info);
    virtual void updateSurrLevelRange(const RangeInfo &info);
    virtual void updateVolumeLevelRange(const RangeInfo &info);
    virtual void v24();
    virtual void updateSoundSetList(const SoundSetListInfo &info);
    virtual void updateSink(const SinkInfo &info);
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void updateMenuVolumeRange(const CConn &conn, const RangeInfo &info);
    virtual void updateMenuInputGainOffsetRange(const CConn &conn, const RangeInfo &info);
    virtual void updateSurroundOnOff(const CConn &conn, const int &value);
    virtual void updateVolEntRange(const int &type, const RangeInfo &info);

    char m_4[0x120];
    SinkInfo m_sinkInfo;
};

class CSoundSettingsOwner {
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
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void setAmpParam(const int &id, const short &value);
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void setActiveMutePin(const int &pin);

    void setDriveSide(int side) __asm__("FUN_087e93f8");
    CSPHSoundStub *stub() { return (CSPHSoundStub *)((char *)this + 0xe0); }

    char m_4[0x582 - 4];
    short m_volumeOffset1;
    short m_volumeOffset2;
};

class CHBClient_0871a370;
class CHBClient_08391a80;
class CHBClient_083967d0;

class CPersistentData {
public:
    CPersistentData(const CPersistentData &d);
    ~CPersistentData();
    int count() const { return m_count; }
    const char &at(int i) const __asm__("FUN_0835cd80");

private:
    int m_count;
    int m_4[3];
};

struct CAMMuteData {
    void request(int id, CHBClient_0871a370 *client) __asm__("FUN_087195f0");
    void requestReadInt(int nameSpace, long long key) __asm__("FUN_087196d0");
    void requestReadData(int nameSpace, long long key) __asm__("FUN_08719718");

    const int &result() const { return m_result; }
    const long long &key() const { return m_key; }
    const int &status() const { return m_a0; }
    const int &intValue() const { return m_intValue; }
    const CPersistentData &data() const { return m_data; }

    char m_0[0x94];
    int m_result;
    long long m_key;
    int m_a0;
    int m_intValue;
    CPersistentData m_data;
};

struct CAMMessage {
    char m_0[28];
    unsigned id;
};

struct CAMVolumeLevel {
    int sink;
    int source;
    short volume;
};

struct CAMRange {
    short min;
    short max;
};

struct CAMSinkSource {
    int sink;
    int source;
};

struct CAMSoundData {
    void request(int id, CHBClient_08391a80 *client) __asm__("FUN_0839085c");

    char m_0[0x74];
    CAMSinkSource volumeConn;
    unsigned char volume;
    CAMCharLevel treble;
    CAMCharLevel bass;
    CAMCharLevel balance;
    CAMCharLevel fader;
    char m_b0[0xd8 - 0xb0];
    int volumeState;
    int trebleState;
    int bassState;
    int balanceState;
    int faderState;
};

struct CAMLower {
    int sink;
    int source;
    int type;
    short value;
};

struct CAMSettingsData {
    void request(int id, CHBClient_083967d0 *client) __asm__("FUN_083953b0");
    const int &menuSink() const { return menuConn.sink; }
    const int &menuSource() const { return menuConn.source; }
    void setHandDrive(const int &side) __asm__("FUN_08395894");

    char m_0[100];
    CAMLower lower;
    char m_72[124 - 116];
    short volumeMin;
    short volumeMax;
    CAMRange balance;
    CAMRange bass;
    CAMRange treble;
    CAMRange fader;
    CAMRange subwoofer;
    CAMRange surrLevel;
    CAMRange volumeLevelRange;
    int m_9c;
    CAMSoundSetList soundSetList;
    int m_d0;
    CAMShortLevel inputGainOffset;
    CAMIntLevel audioPilot;
    CAMIntLevel soundSet;
    CAMShortLevel subwooferLevel;
    char m_104[0x110 - 0x104];
    CAMShortLevel surroundLevel;
    CAMVolumeLevel volumeLevel;
    CAMIntLevel surroundOnOff;
    int lowerState;
    char m_138[0x13c - 0x138];
    int inputGainOffsetState;
    char m_140[0x1cc - 0x140];
    CAMSinkSource menuConn;
    CAMRange menuRange;
    int m_1d8;
    CAMRange volEntAPSRange;
    CAMRange volEntNavRange;
};

void avrcpVolumeOwner(char *owner, const short *range);
void avrcpVolumeCar(int conn, int level);

class CHBMessage;

class CHBClient_08391a80 {
public:
    CHBClient_08391a80();
    virtual ~CHBClient_08391a80();
    virtual void onAudioManagement(CHBMessage *msg) = 0;

private:
    int m_4[3];
};

class CHBClient_083967d0 {
public:
    CHBClient_083967d0();
    virtual ~CHBClient_083967d0();
    virtual void onSoundSettings(CHBMessage *msg) = 0;

private:
    int m_4[3];
};

class CHBClient_0871a370 {
public:
    CHBClient_0871a370();
    virtual ~CHBClient_0871a370();
    virtual void onPersistence(CHBMessage *msg) = 0;

private:
    int m_4[3];
};

CAMSoundData *attachSoundBroker(const char *name) __asm__("FUN_0839075c");
void releaseSoundBroker(const char *name) __asm__("FUN_083907e4");
CAMSettingsData *attachSettingsBroker(const char *name) __asm__("FUN_08395324");
void releaseSettingsBroker(const char *name) __asm__("FUN_08395350");
CAMMuteData *attachPersistenceBroker(const char *name) __asm__("FUN_0871951c");
void releasePersistenceBroker(CAMMuteData *broker) __asm__("FUN_08719590");

class CPSoundSettingsHandler : public CHBClient_08391a80, public CHBClient_083967d0, public CHBClient_0871a370 {
public:
    CPSoundSettingsHandler(CSoundSettingsOwner *owner);
    virtual ~CPSoundSettingsHandler();
    virtual void onAudioManagement(CHBMessage *msg) __asm__("FUN_087efe88");
    virtual void onSoundSettings(CHBMessage *msg) __asm__("FUN_087f0f9c");
    virtual void onPersistence(CHBMessage *msg) __asm__("FUN_087f11f4");

    void statusResponseVolEntNavRange() __asm__("FUN_087f0630");
    void statusResponseVolEntAPSRange() __asm__("FUN_087f0728");
    void menuInputGainOffsetRange() __asm__("FUN_087f0820");
    void menuVolumeRange() __asm__("FUN_087f0910");
    void responseLowerInfo() __asm__("FUN_087efefc");
    void soundSetList() __asm__("FUN_087f0eb8");
    void setSink(const int &sink) __asm__("FUN_087ef64c");
    void statusResponseVolumeLevel() __asm__("FUN_087f052c");
    void responseVolumeInfo() __asm__("FUN_087ef91c");
    void statusResponseSurroundOnOff() __asm__("FUN_087efa4c");
    void setRegion(int region) __asm__("FUN_087f11b8");
    void setMutePin() __asm__("FUN_087ef88c");
    void handDriveRead();
    void regionCodeRead();
    void variantRead(CAMMuteData *p);
    void statusResponseAudioPilot() __asm__("FUN_087f0124");
    void statusResponseSoundSet() __asm__("FUN_087f022c");
    void statusResponseSubwoofer() __asm__("FUN_087f0320");
    void statusResponseSurroundLevel() __asm__("FUN_087f0420");
    void volumeRange() __asm__("FUN_087f0e28");
    void responseFaderInfo() __asm__("FUN_087efafc");
    void responseBalanceInfo() __asm__("FUN_087efbe0");
    void responseBassInfo() __asm__("FUN_087efcc4");
    void responseTrebleInfo() __asm__("FUN_087efda4");
    void responseInputGainOffsetInfo() __asm__("FUN_087f0040");
    void volumeLevelRange() __asm__("FUN_087f0a1c");
    void surrLevelRange() __asm__("FUN_087f0ab0");
    void subwooferRange() __asm__("FUN_087f0b44");
    void faderRange() __asm__("FUN_087f0bd8");
    void trebleRange() __asm__("FUN_087f0c6c");
    void bassRange() __asm__("FUN_087f0d00");
    void balanceRange() __asm__("FUN_087f0d94");

    CAMSoundData *m_sound;
    CAMSettingsData *m_data;
    CAMMuteData *m_mute;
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

void CPSoundSettingsHandler::volumeLevelRange()
{
    CHBTrace trace(&traceSoundSettings);
    CAMRange &range = m_data->volumeLevelRange;
    trace.info(msgVolumeLevelRange, range.min, range.max);
    RangeInfo info;
    info.minRange = range.min;
    info.maxRange = range.max;
    m_owner->stub()->updateVolumeLevelRange(info);
}

void CPSoundSettingsHandler::surrLevelRange()
{
    CHBTrace trace(&traceSoundSettings);
    CAMRange &range = m_data->surrLevel;
    trace.info(msgSurrLevelRange, range.min, range.max);
    RangeInfo info;
    info.minRange = range.min;
    info.maxRange = range.max;
    m_owner->stub()->updateSurrLevelRange(info);
}

void CPSoundSettingsHandler::subwooferRange()
{
    CHBTrace trace(&traceSoundSettings);
    CAMRange &range = m_data->subwoofer;
    trace.info(msgSubwooferRange, range.min, range.max);
    RangeInfo info;
    info.minRange = range.min;
    info.maxRange = range.max;
    m_owner->stub()->updateSubwooferRange(info);
}

void CPSoundSettingsHandler::faderRange()
{
    CHBTrace trace(&traceSoundSettings);
    CAMRange &range = m_data->fader;
    trace.info(msgFaderRange, range.min, range.max);
    RangeInfo info;
    info.minRange = range.min;
    info.maxRange = range.max;
    m_owner->stub()->updateFaderRange(info);
}

void CPSoundSettingsHandler::trebleRange()
{
    CHBTrace trace(&traceSoundSettings);
    CAMRange &range = m_data->treble;
    trace.info(msgTrebleRange, range.min, range.max);
    RangeInfo info;
    info.minRange = range.min;
    info.maxRange = range.max;
    m_owner->stub()->updateTrebleRange(info);
}

void CPSoundSettingsHandler::bassRange()
{
    CHBTrace trace(&traceSoundSettings);
    CAMRange &range = m_data->bass;
    trace.info(msgBassRange, range.min, range.max);
    RangeInfo info;
    info.minRange = range.min;
    info.maxRange = range.max;
    m_owner->stub()->updateBassRange(info);
}

void CPSoundSettingsHandler::balanceRange()
{
    CHBTrace trace(&traceSoundSettings);
    CAMRange &range = m_data->balance;
    trace.info(msgBalanceRange, range.min, range.max);
    RangeInfo info;
    info.minRange = range.min;
    info.maxRange = range.max;
    m_owner->stub()->updateBalanceRange(info);
}

void CPSoundSettingsHandler::responseFaderInfo()
{
    CHBTrace trace(&traceSoundSettings);
    CAMSoundData *sound = m_sound;
    CAMCharLevel &level = sound->fader;
    if (sound->faderState == 2) {
        CConn conn;
        conn.m_id = 0;
        if (connectionLookup(level.sink, level.source, conn) && !connectionZone(&conn)) {
            if (trace.isEnabled(64))
                trace.debug(msgFaderInfo, connectionName(conn), level.value);
            FaderInfo info;
            info.connection = conn.m_id;
            info.value = level.value;
            m_owner->stub()->updateFader(info);
        }
    }
}

void CPSoundSettingsHandler::responseBalanceInfo()
{
    CHBTrace trace(&traceSoundSettings);
    CAMSoundData *sound = m_sound;
    CAMCharLevel &level = sound->balance;
    if (sound->balanceState == 2) {
        CConn conn;
        conn.m_id = 0;
        if (connectionLookup(level.sink, level.source, conn) && !connectionZone(&conn)) {
            if (trace.isEnabled(64))
                trace.debug(msgBalanceInfo, connectionName(conn), level.value);
            BalanceInfo info;
            info.connection = conn.m_id;
            info.value = level.value;
            m_owner->stub()->updateBalance(info);
        }
    }
}

void CPSoundSettingsHandler::responseBassInfo()
{
    CHBTrace trace(&traceSoundSettings);
    CAMSoundData *sound = m_sound;
    CAMCharLevel &level = sound->bass;
    if (sound->bassState == 2) {
        CConn conn;
        conn.m_id = 0;
        if (connectionLookup(level.sink, level.source, conn) && !connectionZone(&conn)) {
            if (trace.isEnabled(64))
                trace.debug(msgBassInfo, connectionName(conn), level.value);
            BassInfo info;
            info.connection = conn.m_id;
            info.value = level.value;
            m_owner->stub()->updateBass(info);
        }
    }
}

void CPSoundSettingsHandler::responseTrebleInfo()
{
    CHBTrace trace(&traceSoundSettings);
    CAMSoundData *sound = m_sound;
    CAMCharLevel &level = sound->treble;
    if (sound->trebleState == 2) {
        CConn conn;
        conn.m_id = 0;
        if (connectionLookup(level.sink, level.source, conn) && !connectionZone(&conn)) {
            if (trace.isEnabled(64))
                trace.debug(msgTrebleInfo, connectionName(conn), level.value);
            TrebleInfo info;
            info.connection = conn.m_id;
            info.value = level.value;
            m_owner->stub()->updateTreble(info);
        }
    }
}

void CPSoundSettingsHandler::responseLowerInfo()
{
    CHBTrace trace(&traceSoundSettings);
    CAMSettingsData *data = m_data;
    CAMLower &lower = data->lower;
    if (data->lowerState == 2) {
        CConn conn;
        conn.m_id = 0;
        if (connectionLookup(lower.sink, data->lower.source, conn) && !connectionZone(&conn)) {
            LowerInfo info;
            short &value = info.value;
            info.connection = conn.m_id;
            value = data->lower.value;
            int type = lower.type;
            if (type == 1) {
                if (trace.isEnabled(64))
                    trace.debug(msgLowerNav, connectionName(conn), value);
                info.entType = 0;
            } else if (type == 0) {
                if (trace.isEnabled(64))
                    trace.debug(msgLowerAPS, connectionName(conn), value);
                info.entType = 1;
            } else {
                trace.warning(msgLowerNA, info.entType);
                return;
            }
            m_owner->stub()->updateLower(info);
        }
    }
}

void CPSoundSettingsHandler::responseInputGainOffsetInfo()
{
    CHBTrace trace(&traceSoundSettings);
    CAMShortLevel &level = m_data->inputGainOffset;
    if (m_data->inputGainOffsetState == 2) {
        CConn conn;
        conn.m_id = 0;
        if (connectionLookup(level.sink, level.source, conn) && !connectionZone(&conn)) {
            if (trace.isEnabled(64))
                trace.debug(msgInputGainOffsetInfo, connectionName(conn), level.value);
            InputGainOffsetInfo info;
            info.connection = conn.m_id;
            info.value = level.value;
            m_owner->stub()->updateInputGainOffset(info);
        }
    }
}

void CPSoundSettingsHandler::statusResponseAudioPilot()
{
    CHBTrace trace(&traceSoundSettings);
    switch (m_state) {
    case 3:
    case 6:
    case 8:
        trace.info(msgAudioPilotNotAmp, m_state);
        return;
    }
    CConn conn;
    conn.m_id = 0;
    CAMIntLevel &level = m_data->audioPilot;
    int value = level.value != 1;
    if (connectionLookup(level.sink, level.source, conn) && !connectionZone(&conn)) {
        if (trace.isEnabled(64))
            trace.debug(msgAudioPilot, connectionName(conn), value);
        AudioPilotInfo info;
        info.connection = conn.m_id;
        info.value = value;
        m_owner->stub()->updateAudioPilot(info);
    }
}

void CPSoundSettingsHandler::statusResponseSoundSet()
{
    CHBTrace trace(&traceSoundSettings);
    switch (m_state) {
    case 1:
    case 8:
        trace.info(msgSoundSetNotAmp, m_state);
        return;
    }
    CConn conn;
    conn.m_id = 0;
    CAMIntLevel &level = m_data->soundSet;
    int value = level.value;
    if (connectionLookup(level.sink, level.source, conn) && !connectionZone(&conn)) {
        if (trace.isEnabled(64))
            trace.debug(msgSoundSet, connectionName(conn), value);
        SoundSetInfo info;
        info.connection = conn.m_id;
        info.value = value;
        m_owner->stub()->updateSoundSet(info);
    }
}

void CPSoundSettingsHandler::statusResponseSubwoofer()
{
    CHBTrace trace(&traceSoundSettings);
    switch (m_state) {
    case 2:
        break;
    default:
        trace.info(msgSubwooferNotAmp, m_state);
        return;
    }
    CConn conn;
    conn.m_id = 0;
    CAMShortLevel &level = m_data->subwooferLevel;
    if (connectionLookup(level.sink, level.source, conn) && !connectionZone(&conn)) {
        if (trace.isEnabled(64))
            trace.debug(msgSubwoofer, connectionName(conn), level.value);
        SubwooferInfo info;
        info.connection = conn.m_id;
        info.value = level.value;
        m_owner->stub()->updateSubwoofer(info);
    }
}

void CPSoundSettingsHandler::statusResponseSurroundLevel()
{
    CHBTrace trace(&traceSoundSettings);
    switch (m_state) {
    case 1:
    case 2:
    case 8:
        trace.info(msgSurroundLevelNotAmp, m_state);
        return;
    }
    CConn conn;
    conn.m_id = 0;
    CAMShortLevel &level = m_data->surroundLevel;
    if (connectionLookup(level.sink, level.source, conn) && !connectionZone(&conn)) {
        if (trace.isEnabled(64))
            trace.debug(msgSurroundLevel, connectionName(conn), level.value);
        SurroundLevelInfo info;
        info.connection = conn.m_id;
        info.value = level.value;
        m_owner->stub()->updateSurroundLevel(info);
    }
}






void CPSoundSettingsHandler::statusResponseSurroundOnOff()
{
    CHBTrace trace(&traceSoundSettings);
    CConn conn;
    conn.m_id = 0;
    CAMIntLevel &level = m_data->surroundOnOff;
    if (connectionLookup(level.sink, level.source, conn) && !connectionZone(&conn)) {
        if (trace.isEnabled(64))
            trace.debug(msgSurroundOnOff, connectionName(conn), level.value);
        m_owner->stub()->updateSurroundOnOff(conn, level.value);
    }
}

void CPSoundSettingsHandler::onAudioManagement(CHBMessage *msg)
{
    switch (((CAMMessage *)msg)->id) {
    case 0xc0000000:
        responseVolumeInfo();
        break;
    case 0xc0000004:
        responseFaderInfo();
        break;
    case 0xc0000003:
        responseBalanceInfo();
        break;
    case 0xc0000002:
        responseBassInfo();
        break;
    case 0xc0000001:
        responseTrebleInfo();
        break;
    }
}

void CPSoundSettingsHandler::setRegion(int region)
{
    if ((unsigned)(region - 9301) < 4)
        m_owner->setDriveSide(3);
    else
        m_owner->setDriveSide(2);
}

void CPSoundSettingsHandler::responseVolumeInfo()
{
    CHBTrace trace(&traceSoundSettings);
    CAMSoundData *sound = m_sound;
    CAMSinkSource &key = sound->volumeConn;
    if (sound->volumeState == 2) {
        CConn conn;
        conn.m_id = 0;
        if (connectionLookup(key.sink, sound->volumeConn.source, conn) && conn.m_id != 0) {
            if (trace.isEnabled(64))
                trace.debug(msgResponseVolumeInfo, connectionName(conn), sound->volume);
            RespVolumeInfo info;
            info.connection = conn.m_id;
            info.value = sound->volume;
            m_owner->stub()->updateVolumeInfo(info);
            avrcpVolumeOwner((char *)m_owner, &m_data->volumeMin);
            avrcpVolumeCar(conn.m_id, sound->volume);
            unsigned char volume = sound->volume;
            if (volume == 0)
                errorMemoryEntry(15, 34, 0, conn.m_id, 0, volume, volume);
        } else {
            trace.warning(msgResponseVolumeNA, sourceText(key.sink), sinkText(key.source));
        }
    }
}


CPSoundSettingsHandler::CPSoundSettingsHandler(CSoundSettingsOwner *owner)
    : m_sound(attachSoundBroker(soundSettingsName)), m_data(attachSettingsBroker(soundSettingsName)),
      m_mute(attachPersistenceBroker(persistenceName)), m_owner(owner), m_state(8)
{
    m_mute->request(0x80000003, this);
    m_mute->request(0x80000001, this);
    m_mute->requestReadData(3, 18);
    m_mute->requestReadInt(4, 0x40000);
    m_mute->requestReadInt(4, 0x40001);
    m_sound->request(0xc0000000, this);
    m_sound->request(0xc0000004, this);
    m_sound->request(0xc0000003, this);
    m_sound->request(0xc0000001, this);
    m_sound->request(0xc0000002, this);
    m_data->request(0xc0000000, this);
    m_data->request(0xc0000002, this);
    m_data->request(0xc0000004, this);
    m_data->request(0xc0000005, this);
    m_data->request(0xc0000006, this);
    m_data->request(0xc0000007, this);
    m_data->request(0xc0000008, this);
    m_data->request(0xc0000009, this);
    m_data->request(0xc000000a, this);
    m_data->request(0xc0000014, this);
    m_data->request(0xc000000c, this);
    m_data->request(0xc0000015, this);
    m_data->request(0x80000001, this);
    m_data->request(0x80000005, this);
    m_data->request(0x80000003, this);
    m_data->request(0x80000004, this);
}

CPSoundSettingsHandler::~CPSoundSettingsHandler()
{
    releaseSoundBroker(soundSettingsName);
    releaseSettingsBroker(soundSettingsName);
    releasePersistenceBroker(m_mute);
}

void CPSoundSettingsHandler::onSoundSettings(CHBMessage *msg)
{
    switch (((CAMMessage *)msg)->id) {
    case 0xc0000000:
        responseLowerInfo();
        break;
    case 0xc0000002:
        responseInputGainOffsetInfo();
        break;
    case 0xc000000e:
        statusResponseAudioPilot();
        break;
    case 0xc000000f:
        statusResponseSoundSet();
        break;
    case 0xc0000010:
        statusResponseSubwoofer();
        break;
    case 0xc0000012:
        statusResponseSurroundLevel();
        break;
    case 0xc0000013:
        statusResponseVolumeLevel();
        break;
    case 0xc0000015:
        statusResponseSurroundOnOff();
        break;
    case 0xc0000004:
        volumeRange();
        break;
    case 0xc0000005:
        balanceRange();
        break;
    case 0xc0000006:
        bassRange();
        break;
    case 0xc0000007:
        trebleRange();
        break;
    case 0xc0000008:
        faderRange();
        break;
    case 0xc0000009:
        subwooferRange();
        break;
    case 0xc000000a:
        surrLevelRange();
        break;
    case 0xc0000014:
        volumeLevelRange();
        break;
    case 0xc000000c:
        soundSetList();
        break;
    case 0x80000001:
        menuVolumeRange();
        break;
    case 0x80000005:
        menuInputGainOffsetRange();
        break;
    case 0x80000003:
        statusResponseVolEntAPSRange();
        break;
    case 0x80000004:
        statusResponseVolEntNavRange();
        break;
    }
}

void CPSoundSettingsHandler::soundSetList()
{
    CHBTrace trace(&traceSoundSettings);
    CAMSoundSetList &list = m_data->soundSetList;
    trace.info(msgSoundSetListHead);
    trace.info(msgSoundSetList, list.normal, list.front, list.rear, list.surrFront, list.surrRear, list.all,
               list.symmetric, list.driver);
    SoundSetListInfo info;
    info.list.normal = list.normal;
    info.list.front = list.front;
    info.list.rear = list.rear;
    info.list.surrFront = list.surrFront;
    info.list.surrRear = list.surrRear;
    info.list.all = list.all;
    info.list.symmetric = list.symmetric;
    info.list.driver = list.driver;
    info.list.m_32 = list.m_32;
    info.list.m_36 = list.m_36;
    info.list.m_40 = list.m_40;
    info.list.m_44 = list.m_44;
    m_owner->stub()->updateSoundSetList(info);
}

void CPSoundSettingsHandler::setSink(const int &sink)
{
    CHBTrace trace(&traceSoundSettings);
    trace.info(msgSinkName, sink);
    SinkInfo info(m_owner->stub()->m_sinkInfo);
    switch (sink) {
    case 8:
        info.flags[0] = 1;
        m_owner->stub()->updateSink(info);
        return;
    case 9:
        info.flags[1] = 1;
        m_owner->stub()->updateSink(info);
        return;
    case 10:
        info.flags[2] = 1;
        m_owner->stub()->updateSink(info);
        return;
    case 11:
        info.flags[3] = 1;
        m_owner->stub()->updateSink(info);
        return;
    case 12:
        info.flags[4] = 1;
        m_owner->stub()->updateSink(info);
        return;
    case 13:
        info.flags[5] = 1;
        m_owner->stub()->updateSink(info);
        return;
    case 0:
    case 4:
    case 5:
    case 7:
        m_data->request(0xc000000f, this);
        m_data->request(0xc000000e, this);
        m_data->request(0xc0000012, this);
        break;
    case 1:
        m_data->request(0xc000000e, this);
        break;
    case 2:
        m_data->request(0xc000000e, this);
        m_data->request(0xc0000010, this);
        m_data->request(0xc000000f, this);
        break;
    case 3:
    case 6:
        m_data->request(0xc0000012, this);
        m_data->request(0xc000000f, this);
        m_data->request(0xc0000013, this);
        break;
    }
    info.sink = m_state = sink;
    m_owner->stub()->updateSink(info);
    m_mute->requestReadInt(0, 0x2062c);
    m_mute->requestReadInt(3, 0x100002);
}


void CPSoundSettingsHandler::setMutePin()
{
    CHBTrace trace(&traceMutePin);
    int pin = 0;
    switch (m_mute->intValue()) {
    case 1:
        trace.info(msgMutePinNormal2G);
        pin = 1;
        break;
    case 2:
        trace.info(msgMutePinSecurity);
        pin = 2;
        break;
    default:
        trace.info(msgMutePinNormal);
        break;
    }
    m_owner->setActiveMutePin(pin);
}

void CPSoundSettingsHandler::statusResponseVolEntNavRange()
{
    CHBTrace trace(&traceSoundSettings);
    CAMRange &range = m_data->volEntNavRange;
    CConn conn;
    conn.m_id = 0;
    int sink = m_data->menuSink();
    int source = m_data->menuSource();
    if (connectionLookup(sink, source, conn)) {
        int zone = connectionZone(&conn);
        if (zone == 0) {
            if (trace.isEnabled(64))
                trace.debug(msgVolEntNavRange, connectionName(conn), range.min, range.max);
            RangeInfo info;
            info.minRange = range.min;
            info.maxRange = range.max;
            m_owner->stub()->updateVolEntRange((int)zone, info);
        }
    }
}

void CPSoundSettingsHandler::statusResponseVolEntAPSRange()
{
    CHBTrace trace(&traceSoundSettings);
    CAMRange &range = m_data->volEntAPSRange;
    CConn conn;
    conn.m_id = 0;
    int sink = m_data->menuSink();
    int source = m_data->menuSource();
    if (connectionLookup(sink, source, conn) && !connectionZone(&conn)) {
        if (trace.isEnabled(64))
            trace.debug(msgVolEntAPSRange, connectionName(conn), range.min, range.max);
        RangeInfo info;
        info.minRange = range.min;
        info.maxRange = range.max;
        m_owner->stub()->updateVolEntRange(1, info);
    }
}

void CPSoundSettingsHandler::menuInputGainOffsetRange()
{
    CHBTrace trace(&traceSoundSettings);
    CAMRange &range = m_data->menuRange;
    CConn conn;
    conn.m_id = 0;
    int sink = m_data->menuSink();
    int source = m_data->menuSource();
    if (connectionLookup(sink, source, conn) && !connectionZone(&conn)) {
        if (trace.isEnabled(64))
            trace.debug(msgMenuInputGainOffsetRange, connectionName(conn), range.min, range.max);
        RangeInfo info;
        info.minRange = range.min;
        info.maxRange = range.max;
        m_owner->stub()->updateMenuInputGainOffsetRange(conn, info);
    }
}

void CPSoundSettingsHandler::menuVolumeRange()
{
    CHBTrace trace(&traceSoundSettings);
    CAMRange &range = m_data->menuRange;
    CConn conn;
    conn.m_id = 0;
    int sink = m_data->menuSink();
    int source = m_data->menuSource();
    if (connectionLookup(sink, source, conn)) {
        if (trace.isEnabled(64))
            trace.debug(msgMenuVolumeRange, connectionName(conn), range.min, range.max);
        RangeInfo info;
        switch (conn.m_id) {
        case 83:
        case 84:
        case 86:
        case 87:
        case 89:
        case 90:
        case 92:
            info.minRange = range.min;
            info.maxRange = range.max;
            break;
        default:
            info.minRange = 0;
            info.maxRange = 30;
            break;
        }
        m_owner->stub()->updateMenuVolumeRange(conn, info);
    }
}

inline void CPSoundSettingsHandler::handDriveRead()
{
    CHBTrace trace(&traceMutePin);
    if (*(const char *)&m_mute->intValue()) {
        trace.info(msgRightHandCar);
        m_data->setHandDrive(2);
    } else {
        trace.info(msgLeftHandCar);
        m_data->setHandDrive(1);
    }
}

inline void CPSoundSettingsHandler::regionCodeRead()
{
    CHBTrace trace(&traceMutePin);
    unsigned char region = m_mute->intValue();
    trace.info(msgRegionCode, region);
    if (region == 2) {
        m_owner->setAmpParam(12, ampRegion2A);
        m_owner->setAmpParam(28, ampRegion2B);
    } else if ((unsigned char)(region - 3) <= 1) {
        m_owner->setAmpParam(29, ampRegion34A);
        m_owner->setAmpParam(12, ampRegion34B);
    }
}

inline void CPSoundSettingsHandler::variantRead(CAMMuteData *p)
{
    CPersistentData data(p->data());
    if (data.count() > 0) {
        CHBTrace trace(&traceMutePin);
        int variant = (data.at(1) << 8 & 0xff00) | (unsigned char)data.at(2);
        trace.info(msgVariantFound, variant);
        setRegion(variant);
        m_mute->requestReadInt(3, 0x11000f);
    }
}

void CPSoundSettingsHandler::onPersistence(CHBMessage *msg)
{
    CAMMuteData *p = m_mute;
    long long key = p->key();
    unsigned id = ((CAMMessage *)msg)->id;
    if (id == 0x80000001) {
        switch (key) {
        case 0x2062c:
            if (p->result() == 0)
                setMutePin();
            break;
        case 0x100002:
            if (p->result() == 3)
                handDriveRead();
            break;
        case 0x11000f:
            if (p->result() == 3 && p->status() == 0)
                regionCodeRead();
            break;
        case 0x40000:
            if (p->result() == 4)
                m_owner->m_volumeOffset1 = (unsigned char)p->intValue() * 100;
            break;
        case 0x40001:
            if (p->result() == 4)
                m_owner->m_volumeOffset2 = (unsigned char)p->intValue() * 100;
            break;
        }
    } else if (id == 0x80000003) {
        if (key == 18 && p->result() == 3)
            variantRead(p);
    }
}
