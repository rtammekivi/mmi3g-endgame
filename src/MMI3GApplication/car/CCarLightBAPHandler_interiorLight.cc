/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN20IntLightCapabilitiesC1ERKS_=0x09159e30 _ZN20IntLightCapabilitiesD1Ev=0x09159e44 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceInteriorLight __asm__("d_09cfea90");
extern const char sIntLightRecord[] __asm__("s_09676da0");
extern const char sIntLightInvalidOPState[] __asm__("s_09676dd8");
extern const char sIntLightProfile[] __asm__("s_09676e0c");
extern const char sIntLightStandard[] __asm__("s_09676e34");
extern const char sIntLightCity[] __asm__("s_09676e6c");
extern const char sIntLightCockpit[] __asm__("s_09676e98");
extern const char sIntLightFond[] __asm__("s_09676ec8");
extern const char sIntLightAddon1[] __asm__("s_09676ef4");
extern const char sIntLightAddon2[] __asm__("s_09676f24");

struct SBits;

int propByte(const void *element) __asm__("FUN_0809d03c");
const SBits *intLightBits(const void *element) __asm__("FUN_0809baa4");
const char *lightProfileName(int profile) __asm__("FUN_0886ac64");

class IntLightCapabilities {
public:
    IntLightCapabilities(const IntLightCapabilities &other);
    ~IntLightCapabilities();

    int cabinLightStandard;
    int cabinLightHighway;
    int cabinLightCity;
    int cabinLightCockpit;
    int cabinLightFond;
    int cabinLightAddOn1;
    int cabinLightAddOn2;
    int cabinLightOFF;
};

extern const unsigned int intLightProfileIndex[6] __asm__("d_096775f4");
void notifyIntLightCapabilities(IntLightCapabilities caps) __asm__("FUN_0886adb8");

class CCarLightModel;

char *interiorLightRecord(CCarLightModel *model) __asm__("FUN_091e4466");

class CCarLightService {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void updateProfile(const int &profile);
    virtual void updateStandard(unsigned char value);
    virtual void updateHighway(unsigned char value);
    virtual void updateCity(unsigned char value);
    virtual void updateCockpit(unsigned char value);
    virtual void updateFond(unsigned char value);
    virtual void updateAddon1(unsigned char value);
    virtual void updateAddon2(unsigned char value);
    void setAttributeValid(int attribute) __asm__("FUN_0915a310");

    char m_pad4[104];
    IntLightCapabilities m_intLightCapabilities;
    int m_off;
    int m_profile;
    int m_standard;
    int m_city;
    int m_cockpit;
    int m_fond;
    int m_addon1;
    int m_addon2;

    const int &standard() const { return m_standard; }
    const int &city() const { return m_city; }
    const int &cockpit() const { return m_cockpit; }
    const int &fond() const { return m_fond; }
    const int &addon1() const { return m_addon1; }
    const int &addon2() const { return m_addon2; }
};

class CCarLightBAPHandler {
public:
    void processStatusInteriorLight(int pos, int error) __asm__("FUN_08869f4c");
    unsigned char lookupState(unsigned char *which, unsigned char e) __asm__("FUN_08869880");
    int dispatchBit(unsigned char *which, unsigned int idx, const SBits *bits, int e) __asm__("FUN_08869a60");
    unsigned char countProfiles() __asm__("FUN_08869eb8");
    int dispatchIntLight(char *rec, unsigned int idx);

    char m_pad0[16];
    CCarLightService *m_service;
    char m_pad20[4];
    CCarLightModel *m_model;
    int m_interiorLightReceived;
    char m_pad32[36];
    unsigned char m_bits;
};

inline int CCarLightBAPHandler::dispatchIntLight(char *rec, unsigned int idx)
{
    const SBits *bits = intLightBits(rec + 0x1ac);
    unsigned char e = propByte(rec + 0x1f0);
    return dispatchBit(&m_bits, idx, bits, e);
}

static inline int isEitherPos(int pos, int a, int b)
{
    return pos == a || pos == b;
}

static inline int isIntLightPos(int pos, int x)
{
    return pos == -1 || pos == x;
}

unsigned char CCarLightBAPHandler::countProfiles()
{
    unsigned char count = 0;
    char *rec = interiorLightRecord(m_model);
    for (unsigned char i = 0; i < 6; i++) {
        const SBits *bits = intLightBits(rec + 0x1ac);
        unsigned char e = propByte(rec + 0x1f0);
        if (dispatchBit(&m_bits, intLightProfileIndex[i], bits, e))
            count++;
    }
    return count;
}

void CCarLightBAPHandler::processStatusInteriorLight(int pos, int error)
{
    CHBTrace trace(&traceInteriorLight);
    if (error == 0) {
        char *rec = interiorLightRecord(m_model);
        trace.info(sIntLightRecord, pos);
        m_interiorLightReceived = 1;
        if (m_service) {
            if ((unsigned int)(pos + 1) <= 2) {
                IntLightCapabilities *caps = &m_service->m_intLightCapabilities;
                const SBits *bits;
                unsigned char e;
                lookupState(&m_bits, propByte(rec + 0x1f0));
                if (dispatchIntLight(rec, 24) && !dispatchIntLight(rec, 25) && !dispatchIntLight(rec, 26)
                    && !dispatchIntLight(rec, 27) && !dispatchIntLight(rec, 28) && !(bits = intLightBits(rec + 0x1ac), e = propByte(rec + 0x1f0), dispatchBit(&m_bits, 29, bits, e))) {
                    caps->cabinLightStandard = dispatchIntLight(rec, 24);
                    caps->cabinLightOFF = 0;
                    caps->cabinLightHighway = 0;
                    caps->cabinLightCity = 0;
                    caps->cabinLightCockpit = 0;
                    caps->cabinLightFond = 0;
                    caps->cabinLightAddOn1 = 0;
                    caps->cabinLightAddOn2 = 0;
                } else {
                    caps->cabinLightStandard = 0;
                    caps->cabinLightHighway = dispatchIntLight(rec, 24);
                    caps->cabinLightCity = dispatchIntLight(rec, 25);
                    caps->cabinLightCockpit = dispatchIntLight(rec, 26);
                    caps->cabinLightFond = dispatchIntLight(rec, 27);
                    caps->cabinLightAddOn1 = dispatchIntLight(rec, 28);
                    caps->cabinLightAddOn2 = dispatchIntLight(rec, 29);
                    int state = propByte(rec + 0x1f0);
                    if ((unsigned char)state == lookupState(&m_bits, propByte(rec + 0x1f0))) {
                        caps->cabinLightOFF = countProfiles() > 1 ? ((unsigned char)propByte(rec + 0x1f0) == 0 ? 2 : 1) : 0;
                    } else {
                        trace.info(sIntLightInvalidOPState);
                    }
                }
                m_service->setAttributeValid(0xc000000d);
                notifyIntLightCapabilities(*caps);
            }
            if (isEitherPos(pos, -1, 3) || isEitherPos(pos, 5, 7) || isEitherPos(pos, 9, 11) || pos == 13) {
                int profile = 0;
                if ((unsigned char)propByte(rec + 0x220) == 1)
                    profile = 2;
                else if ((unsigned char)propByte(rec + 0x250) == 1)
                    profile = 3;
                else if ((unsigned char)propByte(rec + 0x280) == 1)
                    profile = 4;
                else if ((unsigned char)propByte(rec + 0x2b0) == 1)
                    profile = 5;
                else if ((unsigned char)propByte(rec + 0x2e0) == 1)
                    profile = 6;
                else if ((unsigned char)propByte(rec + 0x310) == 1)
                    profile = 7;
                m_service->updateProfile(profile);
                trace.info(sIntLightProfile, lightProfileName(profile));
            }
            if (isIntLightPos(pos, 4)) {
                int standard = (unsigned char)propByte(rec + 0x238) / 10;
                m_service->updateStandard(standard);
                int highway = (unsigned char)propByte(rec + 0x238) / 10;
                m_service->updateHighway(highway);
                trace.info(sIntLightStandard, m_service->standard());
            }
            if (isIntLightPos(pos, 6)) {
                int value = (unsigned char)propByte(rec + 0x268) / 10;
                m_service->updateCity(value);
                trace.info(sIntLightCity, m_service->city());
            }
            if (isIntLightPos(pos, 8)) {
                int value = (unsigned char)propByte(rec + 0x298) / 10;
                m_service->updateCockpit(value);
                trace.info(sIntLightCockpit, m_service->cockpit());
            }
            if (isIntLightPos(pos, 10)) {
                int value = (unsigned char)propByte(rec + 0x2c8) / 10;
                m_service->updateFond(value);
                trace.info(sIntLightFond, m_service->fond());
            }
            if (isIntLightPos(pos, 12)) {
                int value = (unsigned char)propByte(rec + 0x2f8) / 10;
                m_service->updateAddon1(value);
                trace.info(sIntLightAddon1, m_service->addon1());
            }
            if (isIntLightPos(pos, 14)) {
                int value = (unsigned char)propByte(rec + 0x328) / 10;
                m_service->updateAddon2(value);
                trace.info(sIntLightAddon2, m_service->addon2());
            }
        }
    }
}
