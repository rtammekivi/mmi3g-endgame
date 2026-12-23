/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17ExtLightAvailableC1ERKS_=0x09159d6c _ZN17ExtLightAvailableD1Ev=0x09159d80 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceComingLeavingTime __asm__("d_09cfe994");
extern const char sComingLeavingTime[] __asm__("s_09676240");

int propByte(const void *element) __asm__("FUN_0809d03c");
int propValue(const void *element) __asm__("FUN_0809e6ec");
const char *lightTimeState(int value) __asm__("FUN_0886ace0");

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

class CCarLightModel {
public:
    char *comingLeavingTime() __asm__("FUN_091f3822");
    char *fahrlicht() __asm__("FUN_091f3836");
};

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
    virtual void updateComingLeavingMode(int mode);
    virtual void updateComingLeavingTime(int time);
    void setAttributeValid(int attribute) __asm__("FUN_0915a310");
    const int &comingLeavingTime() const { return m_c4; }
    const int &leavingHome() const { return m_c8; }

    char m_pad4[168];
    ExtLightAvailable m_extLightAvailable;
    int m_c4;
    int m_c8;
    int m_cc;
    int m_d0;
    int m_d4;
    int m_d8;
};

class CCarLightCDEFHandler {
public:
    void processStatusComingLeavingTime(int error) __asm__("FUN_08867fb4");

    char m_pad0[16];
    CCarLightService *m_service;
    char m_pad20[4];
    CCarLightModel *m_model;
    char m_pad28[12];
    int m_comingLeavingTimeReceived;
    int m_fahrlichtReceived;
};

void CCarLightCDEFHandler::processStatusComingLeavingTime(int error)
{
    CHBTrace trace(&traceComingLeavingTime);
    if (error == 0) {
        m_comingLeavingTimeReceived = 1;
        if (m_service != 0) {
            char *clt = m_model->comingLeavingTime();
            ExtLightAvailable *caps = &m_service->m_extLightAvailable;
            char *fl = m_model->fahrlicht();
            int mode = (unsigned char)propByte(clt + 0x1a8);
            m_service->updateComingLeavingMode(mode);
            int time = propValue(clt + 0x1c0);
            m_service->updateComingLeavingTime(time);
            trace.info(sComingLeavingTime, m_service->comingLeavingTime(), lightTimeState(m_service->leavingHome()));
            caps->a3 = propValue(fl + 0x1bc) ? 2 : 0;
            caps->a4 = propValue(fl + 0x1e4) ? 2 : 0;
            caps->a5 = 0;
            caps->a2 = propValue(fl + 0x238) ? 2 : 0;
            caps->a0 = propValue(clt + 0x1e8) ? 2 : 0;
            caps->a1 = propValue(clt + 0x1d4) ? 2 : 0;
            if (m_fahrlichtReceived == 1) {
                m_service->setAttributeValid(0xc000000b);
                notifyExtLightAvailable(*caps);
            }
        }
    }
}
