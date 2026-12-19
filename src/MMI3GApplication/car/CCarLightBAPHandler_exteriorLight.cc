/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17ExtLightAvailableC1ERKS_=0x09159d6c _ZN17ExtLightAvailableD1Ev=0x09159d80 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceExteriorLight __asm__("d_09cfea84");
extern const char sExtLightRecord[] __asm__("s_09676c60");
extern const char sExtLightDayLight[] __asm__("s_09676c98");
extern const char sExtLightTouristLight[] __asm__("s_09676cc8");
extern const char sExtLightComingHome[] __asm__("s_09676cfc");
extern const char sExtLightLeavingHome[] __asm__("s_09676d30");
extern const char sExtLightSensitivity[] __asm__("s_09676d64");

struct SBits;

int propByte(const void *element) __asm__("FUN_0809d03c");
const SBits *extLightBits(const void *element) __asm__("FUN_0809baa4");
const char *lightTimeState(int value) __asm__("FUN_0886ace0");
const char *lightSensitivityName(int value) __asm__("FUN_0886ac20");

class ExtLightAvailable {
public:
    ExtLightAvailable(const ExtLightAvailable &other);
    ~ExtLightAvailable();

    int a0;
    int a1;
    int a2;
    int a3;
    int a4;
    int a5;
};

void notifyExtLightAvailable(ExtLightAvailable caps) __asm__("FUN_0886ad00");

class CCarLightModel;

char *exteriorLightRecord(CCarLightModel *model) __asm__("FUN_091e448e");

class CCarLightService {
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
    virtual void updateComingHome(int value);
    virtual void updateLeavingHome(int value);
    virtual void updateLightSensor(const int &value);
    virtual void v17();
    virtual void updateDayLight(int value);
    virtual void updateTouristLight(int value);
    void setAttributeValid(int attribute) __asm__("FUN_0915a310");

    char m_pad4[168];
    ExtLightAvailable m_extLightAvailable;
    int m_comingHome;
    int m_leavingHome;
    int m_sensitivity;
    int m_d0;
    int m_dayLight;
    int m_touristLight;
};

class CCarLightBAPHandler {
public:
    void processStatusExteriorLight(int pos, int error) __asm__("FUN_08869ad4");
    int dispatchBit(unsigned char *which, unsigned int idx, const SBits *bits, int e) __asm__("FUN_08869a60");
    int dispatchExtLight(char *rec, unsigned int idx);

    char m_pad0[16];
    CCarLightService *m_service;
    char m_pad20[4];
    CCarLightModel *m_model;
    char m_pad28[4];
    int m_exteriorLightReceived;
    char m_pad36[33];
    unsigned char m_bits;
};

inline int CCarLightBAPHandler::dispatchExtLight(char *rec, unsigned int idx)
{
    const SBits *bits = extLightBits(rec + 0x1ac);
    unsigned char e = propByte(rec + 0x1f0);
    return dispatchBit(&m_bits, idx, bits, e);
}

static inline int isExtLightCapsPos(int pos)
{
    return pos == -1 || pos == 0 || pos == 1 || pos == 5;
}

static inline int isExtLightPos(int pos, int x)
{
    return pos == -1 || pos == x;
}

void CCarLightBAPHandler::processStatusExteriorLight(int pos, int error)
{
    CHBTrace trace(&traceExteriorLight);
    if (error == 0) {
        char *rec = exteriorLightRecord(m_model);
        trace.info(sExtLightRecord, pos);
        m_exteriorLightReceived = 1;
        if (m_service) {
            if (isExtLightCapsPos(pos)) {
                ExtLightAvailable *caps = &m_service->m_extLightAvailable;
                caps->a0 = dispatchExtLight(rec, 26);
                caps->a1 = dispatchExtLight(rec, 27);
                caps->a2 = dispatchExtLight(rec, 28);
                caps->a3 = error;
                caps->a4 = dispatchExtLight(rec, 24);
                if (dispatchExtLight(rec, 25)) {
                    propByte(rec + 0x250);
                    caps->a5 = dispatchExtLight(rec, 25);
                    if (propByte(rec + 0x250) & 1)
                        caps->a5 = 1;
                } else {
                    caps->a5 = 0;
                }
                m_service->setAttributeValid(0xc000000b);
                notifyExtLightAvailable(*caps);
            }
            if (isExtLightPos(pos, 3)) {
                propByte(rec + 0x220);
                m_service->updateDayLight(0);
                if (propByte(rec + 0x220) & 1)
                    m_service->updateDayLight(1);
                trace.info(sExtLightDayLight, lightTimeState(m_service->m_dayLight));
            }
            if (isExtLightPos(pos, 4)) {
                propByte(rec + 0x238);
                m_service->updateTouristLight(0);
                if (propByte(rec + 0x238) & 1)
                    m_service->updateTouristLight(1);
                trace.info(sExtLightTouristLight, lightTimeState(m_service->m_touristLight));
            }
            if (isExtLightPos(pos, 6)) {
                unsigned char comingHome = propByte(rec + 0x268);
                m_service->updateComingHome(comingHome);
                trace.info(sExtLightComingHome, m_service->m_comingHome);
            }
            if (isExtLightPos(pos, 7)) {
                propByte(rec + 0x280);
                m_service->updateLeavingHome(0);
                if (propByte(rec + 0x280) & 1)
                    m_service->updateLeavingHome(1);
                trace.info(sExtLightLeavingHome, lightTimeState(m_service->m_leavingHome));
            }
            if (isExtLightPos(pos, 8)) {
                switch (propByte(rec + 0x298)) {
                case 0:
                    m_service->updateLightSensor(0);
                    break;
                case 1:
                    m_service->updateLightSensor(1);
                    break;
                case 2:
                    m_service->updateLightSensor(2);
                    break;
                }
                trace.info(sExtLightSensitivity, lightSensitivityName(m_service->m_sensitivity));
            }
        }
    }
}
