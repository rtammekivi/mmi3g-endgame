/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceCharisma __asm__("d_09cff288");
extern const char sCharismaRecordPos[] __asm__("s_0967edb4");
extern const char sCharismaOPState[] __asm__("s_0967eddc");
extern const char sCharismaInstalation[] __asm__("s_0967ee04");
extern const char sCharismaDriveConceptSetting[] __asm__("s_0967ee34");
extern const char sCharismaDriveConceptSettingCommitted[] __asm__("s_0967ee6c");
extern const char sCharismaDriveConceptDisable[] __asm__("s_0967eeac");
extern const char sCharismaSteeringSetting[] __asm__("s_0967eee4");
extern const char sCharismaSteeringSettingCommitted[] __asm__("s_0967ef18");
extern const char sCharismaSteeringDisable[] __asm__("s_0967ef54");
extern const char sCharismaSuspensionSetting[] __asm__("s_0967ef88");
extern const char sCharismaSuspensionCommitted[] __asm__("s_0967efbc");
extern const char sCharismaSuspensionDisable[] __asm__("s_0967eff4");
extern const char sCharismaQuattroSportSetting[] __asm__("s_0967f02c");
extern const char sCharismaQuattroSportCommitted[] __asm__("s_0967f064");
extern const char sCharismaQuattroSportDisable[] __asm__("s_0967f09c");
extern const char sCharismaActiveProfile[] __asm__("s_0967f0d4");
extern const char sCharismaConfig[] __asm__("s_0967f104");
extern const char sCharismaConfig2[] __asm__("s_0967f130");
extern const char sCharismaConfig3[] __asm__("s_0967f15c");
extern const char sCharismaConfig4[] __asm__("s_0967f188");
extern const char sCharismaConfig5[] __asm__("s_0967f1b4");
extern const char sCharismaConfig6[] __asm__("s_0967f1e0");
extern const char sCharismaSetupProfiles[] __asm__("s_0967f20c");
extern const char sCharismaSetupIndivSettings[] __asm__("s_0967f240");
extern const char sCharismaDisplayedSFState[] __asm__("s_0967f278");
extern const char sCharismaWinterState[] __asm__("s_0967f2ac");
extern const char sCharismaOffroadState[] __asm__("s_0967f2dc");
extern const char sCharismaDPPresentationASG[] __asm__("s_0967f30c");
extern const char sCharismaDPPresentationFSG[] __asm__("s_0967f344");
extern const char sCharismaAmbienceLightIndivid[] __asm__("s_0967f37c");
extern const char sCharismaAmbienceLightState[] __asm__("s_0967f3b4");
extern const char sCharismaAmbienceLightMod[] __asm__("s_0967f3ec");
extern const char sCharismaActiveSeat[] __asm__("s_0967f420");
extern const char sCharismaActiveSeatState[] __asm__("s_0967f450");
extern const char sCharismaActiveSeatMod[] __asm__("s_0967f484");
extern const char sCharismaSteeringLightIndivid[] __asm__("s_0967f4b8");
extern const char sCharismaSteeringLightState[] __asm__("s_0967f4f0");
extern const char sCharismaSteeringLightMod[] __asm__("s_0967f524");
extern const char sCharismaSoundIndivid[] __asm__("s_0967f54c");
extern const char sCharismaSoundState[] __asm__("s_0967f57c");
extern const char sCharismaSoundMod[] __asm__("s_0967f5a8");
extern const char sCharismaBeltPretensionerIndivid[] __asm__("s_0967f5d4");
extern const char sCharismaBeltPretensionerState[] __asm__("s_0967f610");
extern const char sCharismaBeltPretensionerMod[] __asm__("s_0967f648");
extern const char sCharismaACCIndivid[] __asm__("s_0967f680");
extern const char sCharismaACCState[] __asm__("s_0967f6ac");
extern const char sCharismaACCMod[] __asm__("s_0967f6d8");
extern const char sCharismaDriveConceptName[] __asm__("s_0967f704");
extern const char sCharismaSteeringName[] __asm__("s_0967f734");
extern const char sCharismaSuspensionControlName[] __asm__("s_0967f764");
extern const char sCharismaQuattroSportName[] __asm__("s_0967f794");
extern const char sCharismaAutomaticGearName[] __asm__("s_0967f7c4");
extern const char sCharismaDynamicSteeringName[] __asm__("s_0967f7f4");
extern const char sCharismaAmbienceLightName[] __asm__("s_0967f824");
extern const char sCharismaActiveSeatName[] __asm__("s_0967f854");
extern const char sCharismaSteeringLightName[] __asm__("s_0967f884");
extern const char sCharismaSoundName[] __asm__("s_0967f8b4");
extern const char sCharismaBeltPretensionerName[] __asm__("s_0967f8e4");
extern const char sCharismaACCName[] __asm__("s_0967f914");
extern const char sCharismaDriveConceptDsi[] __asm__("s_0967f944");
extern const char sCharismaSteeringDsi[] __asm__("s_0967f980");
extern const char sCharismaSuspensionDsi[] __asm__("s_0967f9b8");
extern const char sCharismaQuattroDsi[] __asm__("s_0967f9f4");
extern const char sCharismaActiveProfileDsi[] __asm__("s_0967fa2c");
extern const char sCharismaActiveSeatDsi[] __asm__("s_0967fa6c");
extern const char sCharismaAmbLightDsi[] __asm__("s_0967faa8");
extern const char sCharismaSteeringLightDsi[] __asm__("s_0967fae0");
extern const char sCharismaSoundDsi[] __asm__("s_0967fb20");
extern const char sCharismaBeltPretensionerDsi[] __asm__("s_0967fb58");
extern const char sCharismaACCDsi[] __asm__("s_0967fb98");
extern const char sCharismaError[] __asm__("s_0967fbcc");

struct SBits;

int propByte(const void *element) __asm__("FUN_0809d03c");
int propInt(const void *element) __asm__("FUN_0809e6ec");
const SBits *kombiBits(const void *element) __asm__("FUN_0809baa4");
const char *charismaName(int value) __asm__("FUN_08879848");

class CCarKombiService {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void setDriveConcept(const int &value);
    virtual void setSteering(const int &value);
    virtual void setSuspension(const int &value);
    virtual void setQuattro(const int &value);
    virtual void setActiveProfile(const int &value);
    virtual void setAmbienceLight(const int &value);
    virtual void setActiveSeat(const int &value);
    virtual void setSteeringLight(const int &value);
    virtual void setSound(const int &value);
    virtual void setBeltPretensioner(const int &value);
    virtual void setACC(const int &value);

    void setAttributeValid(int attribute) __asm__("FUN_09163cc4");
    const int &getDriveConcept() const { return m_driveConcept; }
    const int &getSteering() const { return m_steering; }
    const int &getSuspension() const { return m_suspension; }
    const int &getQuattro() const { return m_quattro; }
    const int &getActiveProfile() const { return m_activeProfile; }
    const int &getAmbienceLight() const { return m_ambienceLight; }
    const int &getActiveSeat() const { return m_activeSeat; }
    const int &getSteeringLight() const { return m_steeringLight; }
    const int &getSound() const { return m_sound; }
    const int &getBeltPretensioner() const { return m_beltPretensioner; }
    const int &getAcc() const { return m_acc; }

    char m_pad4[0x6c - 4];
    int m_charismaCaps[12];
    int m_driveConcept;
    int m_steering;
    int m_suspension;
    int m_quattro;
    int m_activeProfile;
    int m_ambienceLight;
    int m_activeSeat;
    int m_steeringLight;
    int m_sound;
    int m_beltPretensioner;
    int m_acc;
};

class CCarKombiModel;

char *charismaRecord(CCarKombiModel *model) __asm__("FUN_091e466e");

class CCarKombiBAPHandler {
public:
    void processStatusCharisma(int pos, int error) __asm__("FUN_0887823c");
    void setCapability(int id, const SBits *bits, const unsigned char &state, int *cap, int available, int x) __asm__("FUN_088779fc");

    char m_pad0[16];
    CCarKombiService *m_service;
    char m_pad20[4];
    CCarKombiModel *m_model;
    char m_pad28[4];
    int m_charismaReceived;
};

int carLevelKind(void *self) __asm__("FUN_0887734c");
int mapLevelB(void *self, unsigned v) __asm__("FUN_08877728");

static inline int isCharismaCapsPos(int pos)
{
    return (unsigned int)(pos + 1) <= 2 || pos == 4;
}

static inline int isEitherPos(int pos, int a, int b)
{
    return pos == a || pos == b;
}

static inline int isPos(int pos, int x)
{
    return pos == -1 || pos == x;
}

void CCarKombiBAPHandler::processStatusCharisma(int pos, int error)
{
    CHBTrace trace(&traceCharisma);
    trace.info(sCharismaRecordPos, pos);
    if (error == 0) {
        char *rec = charismaRecord(m_model);
        trace.info(sCharismaRecordPos, pos);
        trace.info(sCharismaOPState, (unsigned char)propByte(rec + 0x1f0));
        trace.info(sCharismaInstalation, (unsigned char)propByte(rec + 0x3d0));
        trace.info(sCharismaDriveConceptSetting, propByte(rec + 0x208));
        trace.info(sCharismaDriveConceptSettingCommitted, propByte(rec + 0x220));
        trace.info(sCharismaDriveConceptDisable, propByte(rec + 0x238));
        trace.info(sCharismaSteeringSetting, propByte(rec + 0x250));
        trace.info(sCharismaSteeringSettingCommitted, propByte(rec + 0x268));
        trace.info(sCharismaSteeringDisable, propByte(rec + 0x280));
        trace.info(sCharismaSuspensionSetting, propByte(rec + 0x298));
        trace.info(sCharismaSuspensionCommitted, propByte(rec + 0x2b0));
        trace.info(sCharismaSuspensionDisable, propByte(rec + 0x2c8));
        trace.info(sCharismaQuattroSportSetting, propByte(rec + 0x2e0));
        trace.info(sCharismaQuattroSportCommitted, propByte(rec + 0x2f8));
        trace.info(sCharismaQuattroSportDisable, propByte(rec + 0x310));
        trace.info(sCharismaActiveProfile, propByte(rec + 0x328));
        trace.info(sCharismaConfig, (unsigned char)propByte(rec + 0x340));
        trace.info(sCharismaConfig2, (unsigned char)propByte(rec + 0x358));
        trace.info(sCharismaConfig3, (unsigned char)propByte(rec + 0x370));
        trace.info(sCharismaConfig4, (unsigned char)propByte(rec + 0x388));
        trace.info(sCharismaConfig5, (unsigned char)propByte(rec + 0x3a0));
        trace.info(sCharismaConfig6, (unsigned char)propByte(rec + 0x3b8));
        trace.info(sCharismaSetupProfiles, (unsigned char)propByte(rec + 0x3e8));
        trace.info(sCharismaSetupIndivSettings, (unsigned char)propByte(rec + 0x400));
        trace.info(sCharismaDisplayedSFState, propByte(rec + 0x418));
        trace.info(sCharismaWinterState, propInt(rec + 0x430));
        trace.info(sCharismaOffroadState, propInt(rec + 0x444));
        trace.info(sCharismaDPPresentationASG, propByte(rec + 0x458));
        trace.info(sCharismaDPPresentationFSG, propByte(rec + 0x470));
        trace.info(sCharismaAmbienceLightIndivid, propByte(rec + 0x488));
        trace.info(sCharismaAmbienceLightState, propInt(rec + 0x4a0));
        trace.info(sCharismaAmbienceLightMod, propInt(rec + 0x4b4));
        trace.info(sCharismaActiveSeat, propByte(rec + 0x4c8));
        trace.info(sCharismaActiveSeatState, propInt(rec + 0x4e0));
        trace.info(sCharismaActiveSeatMod, propInt(rec + 0x4f4));
        trace.info(sCharismaSteeringLightIndivid, propByte(rec + 0x508));
        trace.info(sCharismaSteeringLightState, propInt(rec + 0x520));
        trace.info(sCharismaSteeringLightMod, propInt(rec + 0x534));
        trace.info(sCharismaSoundIndivid, propByte(rec + 0x548));
        trace.info(sCharismaSoundState, propInt(rec + 0x560));
        trace.info(sCharismaSoundMod, propInt(rec + 0x574));
        trace.info(sCharismaBeltPretensionerIndivid, propByte(rec + 0x588));
        trace.info(sCharismaBeltPretensionerState, propInt(rec + 0x5a0));
        trace.info(sCharismaBeltPretensionerMod, propInt(rec + 0x5b4));
        trace.info(sCharismaACCIndivid, propByte(rec + 0x5c8));
        trace.info(sCharismaACCState, propInt(rec + 0x5e0));
        trace.info(sCharismaACCMod, propInt(rec + 0x5f4));
        m_charismaReceived = 1;
        unsigned char state = propByte(rec + 0x1f0);
        const SBits *bits = kombiBits(rec + 0x1ac);
        if (m_service) {
            if (isCharismaCapsPos(pos) || isEitherPos(pos, 7, 10) || isEitherPos(pos, 13, 21) || isEitherPos(pos, 23, 22)
                || isEitherPos(pos, 34, 31) || isEitherPos(pos, 37, 40) || isEitherPos(pos, 43, 46)) {
                int *caps = m_service->m_charismaCaps;
                if (carLevelKind(this) == 3) {
                    {
                        int available = propByte(rec + 0x238) == 0;
                        int x = ~propByte(rec + 0x3d0) & 1;
                        setCapability(24, bits, state, &caps[0], available, x);
                    }
                    {
                        int available = propByte(rec + 0x238) == 0;
                        int x = propByte(rec + 0x3d0) & 1;
                        setCapability(24, bits, state, &caps[4], available, x);
                    }
                    {
                        int available = propByte(rec + 0x280) == 0;
                        int x = !((unsigned char)propByte(rec + 0x3d0) & 2);
                        setCapability(25, bits, state, &caps[1], available, x);
                    }
                    {
                        int available = propByte(rec + 0x280) == 0;
                        int x = ((unsigned int)propByte(rec + 0x3d0) >> 1) & 1;
                        setCapability(25, bits, state, &caps[5], available, x);
                    }
                    {
                        int available = propByte(rec + 0x2c8) == 0;
                        setCapability(26, bits, state, &caps[2], available, 1);
                    }
                    {
                        int available = propByte(rec + 0x310) == 0;
                        setCapability(27, bits, state, &caps[3], available, 1);
                    }
                } else {
                    {
                        int available = propByte(rec + 0x238) == 1;
                        int x = ~propByte(rec + 0x3d0) & 1;
                        setCapability(24, bits, state, &caps[0], available, x);
                    }
                    {
                        int available = propByte(rec + 0x238) == 1;
                        int x = propByte(rec + 0x3d0) & 1;
                        setCapability(24, bits, state, &caps[4], available, x);
                    }
                    {
                        int available = propByte(rec + 0x280) == 1;
                        int x = !((unsigned char)propByte(rec + 0x3d0) & 2);
                        setCapability(25, bits, state, &caps[1], available, x);
                    }
                    {
                        int available = propByte(rec + 0x280) == 1;
                        int x = ((unsigned int)propByte(rec + 0x3d0) >> 1) & 1;
                        setCapability(25, bits, state, &caps[5], available, x);
                    }
                    {
                        int available = propByte(rec + 0x2c8) == 1;
                        setCapability(26, bits, state, &caps[2], available, 1);
                    }
                    {
                        int available = propByte(rec + 0x310) == 1;
                        setCapability(27, bits, state, &caps[3], available, 1);
                    }
                }
                {
                    int available = propInt(rec + 0x4b4);
                    setCapability(33, bits, state, &caps[6], available, 1);
                }
                {
                    int available = propInt(rec + 0x4f4);
                    setCapability(34, bits, state, &caps[7], available, 1);
                }
                {
                    int available = propInt(rec + 0x534);
                    setCapability(35, bits, state, &caps[8], available, 1);
                }
                {
                    int available = propInt(rec + 0x574);
                    setCapability(36, bits, state, &caps[9], available, 1);
                }
                {
                    int available = propInt(rec + 0x5b4);
                    setCapability(37, bits, state, &caps[10], available, 1);
                }
                {
                    int available = propInt(rec + 0x5f4);
                    setCapability(38, bits, state, &caps[11], available, 1);
                }
                m_service->setAttributeValid(0xc0000000);
                trace.info(sCharismaDriveConceptName, charismaName(caps[0]));
                trace.info(sCharismaSteeringName, charismaName(caps[1]));
                trace.info(sCharismaSuspensionControlName, charismaName(caps[2]));
                trace.info(sCharismaQuattroSportName, charismaName(caps[3]));
                trace.info(sCharismaAutomaticGearName, charismaName(caps[4]));
                trace.info(sCharismaDynamicSteeringName, charismaName(caps[5]));
                trace.info(sCharismaAmbienceLightName, charismaName(caps[6]));
                trace.info(sCharismaActiveSeatName, charismaName(caps[7]));
                trace.info(sCharismaSteeringLightName, charismaName(caps[8]));
                trace.info(sCharismaSoundName, charismaName(caps[9]));
                trace.info(sCharismaBeltPretensionerName, charismaName(caps[10]));
                trace.info(sCharismaACCName, charismaName(caps[11]));
            }
            if (isPos(pos, 2)) {
                int value = mapLevelB(this, propByte(rec + 0x208));
                m_service->setDriveConcept(value);
                int setting = propByte(rec + 0x208);
                trace.info(sCharismaDriveConceptDsi, setting, m_service->getDriveConcept());
            }
            if (isPos(pos, 5)) {
                int value = mapLevelB(this, propByte(rec + 0x250));
                m_service->setSteering(value);
                int setting = propByte(rec + 0x250);
                trace.info(sCharismaSteeringDsi, setting, m_service->getSteering());
            }
            if (isPos(pos, 8)) {
                int value = mapLevelB(this, propByte(rec + 0x298));
                m_service->setSuspension(value);
                int setting = propByte(rec + 0x298);
                trace.info(sCharismaSuspensionDsi, setting, m_service->getSuspension());
            }
            if (isPos(pos, 11)) {
                int value = mapLevelB(this, propByte(rec + 0x2e0));
                m_service->setQuattro(value);
                int setting = propByte(rec + 0x2e0);
                trace.info(sCharismaQuattroDsi, setting, m_service->getQuattro());
            }
            if (isPos(pos, 14)) {
                int value = mapLevelB(this, propByte(rec + 0x328));
                m_service->setActiveProfile(value);
                int setting = propByte(rec + 0x328);
                trace.info(sCharismaActiveProfileDsi, setting, m_service->getActiveProfile());
            }
            if (isPos(pos, 32)) {
                int value = mapLevelB(this, propByte(rec + 0x4c8));
                m_service->setActiveSeat(value);
                int setting = propByte(rec + 0x4c8);
                trace.info(sCharismaActiveSeatDsi, setting, m_service->getActiveSeat());
            }
            if (isPos(pos, 29)) {
                int value = mapLevelB(this, propByte(rec + 0x488));
                m_service->setAmbienceLight(value);
                int setting = propByte(rec + 0x488);
                trace.info(sCharismaAmbLightDsi, setting, m_service->getAmbienceLight());
            }
            if (isPos(pos, 35)) {
                int value = mapLevelB(this, propByte(rec + 0x508));
                m_service->setSteeringLight(value);
                int setting = propByte(rec + 0x508);
                trace.info(sCharismaSteeringLightDsi, setting, m_service->getSteeringLight());
            }
            if (isPos(pos, 38)) {
                int value = mapLevelB(this, propByte(rec + 0x548));
                m_service->setSound(value);
                int setting = propByte(rec + 0x548);
                trace.info(sCharismaSoundDsi, setting, m_service->getSound());
            }
            if (isPos(pos, 41)) {
                int value = mapLevelB(this, propByte(rec + 0x588));
                m_service->setBeltPretensioner(value);
                int setting = propByte(rec + 0x588);
                trace.info(sCharismaBeltPretensionerDsi, setting, m_service->getBeltPretensioner());
            }
            if (isPos(pos, 44)) {
                int value = mapLevelB(this, propByte(rec + 0x5c8));
                m_service->setACC(value);
                int setting = propByte(rec + 0x5c8);
                trace.info(sCharismaACCDsi, setting, m_service->getAcc());
            }
        }
    } else {
        trace.warning(sCharismaError, pos);
    }
}
