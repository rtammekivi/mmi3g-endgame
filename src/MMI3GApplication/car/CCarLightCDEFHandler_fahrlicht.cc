/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17ExtLightAvailableC1ERKS_=0x09159d6c _ZN17ExtLightAvailableD1Ev=0x09159d80 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceFahrlicht __asm__("d_09cfe988");
extern const char s_096761f0[];

int propByte(const void *element) __asm__("FUN_0809d03c");
int propValue(const void *element) __asm__("FUN_0809e6ec");
int lightTimeState(int value) __asm__("FUN_0886ace0");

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
    virtual void v14();
    virtual void v15();
    virtual void updateLightSensor(const int &value);
    virtual void updateDaytimeRunning(int value);
    virtual void updateHeadlightMode(int value);
    void setAttributeValid(int attribute) __asm__("FUN_0915a310");
    int field(int off)
    {
        __asm__("" : "+r"(off));
        return *(int *)((char *)this + off);
    }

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
    void processStatusFahrlicht(int error) __asm__("FUN_08867dbc");

    char m_pad0[16];
    CCarLightService *m_service;
    char m_pad20[4];
    CCarLightModel *m_model;
    char m_pad28[12];
    int m_comingLeavingTimeReceived;
    int m_fahrlichtReceived;
};

void CCarLightCDEFHandler::processStatusFahrlicht(int error)
{
    CHBTrace trace(&traceFahrlicht);
    if (error == 0) {
        m_fahrlichtReceived = 1;
        if (m_service != 0) {
            char *fl = m_model->fahrlicht();
            ExtLightAvailable *caps = &m_service->m_extLightAvailable;
            int *sensor = &m_service->m_cc;
            char *clt = m_model->comingLeavingTime();
            int mode = propValue(fl + 0x1d0);
            m_service->updateHeadlightMode(mode);
            int drl = propValue(fl + 0x1a8);
            m_service->updateDaytimeRunning(drl);
            int a = lightTimeState(m_service->field(0xd4));
            int b = lightTimeState(m_service->field(0xd0));
            int c = lightTimeState(m_service->field(0xd8));
            trace.info(s_096761f0, a, b, c);
            switch ((unsigned char)propByte(fl + 0x220)) {
            case 0:
                *sensor = 0;
                break;
            case 1:
                *sensor = 1;
                break;
            case 2:
                *sensor = 2;
                break;
            }
            m_service->updateLightSensor(*sensor);
            caps->a3 = propValue(fl + 0x1bc) ? 2 : 0;
            caps->a4 = propValue(fl + 0x1e4) ? 2 : 0;
            caps->a5 = 0;
            caps->a2 = propValue(fl + 0x238) ? 2 : 0;
            caps->a0 = propValue(clt + 0x1e8) ? 2 : 0;
            caps->a1 = propValue(clt + 0x1d4) ? 2 : 0;
            if (m_comingLeavingTimeReceived == 1) {
                m_service->setAttributeValid(0xc000000b);
                m_service->setAttributeValid(0xc0000000);
                notifyExtLightAvailable(*caps);
            }
        }
    }
}
