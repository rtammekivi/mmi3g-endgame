/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c */
#include "CHBTrace.h"

extern const CHBTraceInfo traceZeitLuecke __asm__("d_09cfe2cc");
extern const char sZeitLueckeTimeGap[] __asm__("s_096715e4");
extern const char sZeitLueckeDrivingProgram[] __asm__("s_0967160c");
extern const char sZeitLueckeSystem[] __asm__("s_09671638");
extern const char sZeitLueckeWarning[] __asm__("s_0967165c");

int propByte(const void *element) __asm__("FUN_0809d03c");
int propValue(const void *element) __asm__("FUN_0809e6ec");
const char *availabilityName(int state) __asm__("FUN_0885c364");
const char *systemName(int state) __asm__("FUN_0885c3a8");
const char *timeGapName(int gap) __asm__("FUN_0885c424");
const char *drivingProgramName(int program) __asm__("FUN_0885c474");
const char *warningName(int state) __asm__("FUN_0885c4b8");

struct SAccAvailable {
    int m_pad0;
    int system;
    int warning;
    int timeGap;
};

struct SAwvAvailable {
    int system;
    int warning;
};

class DSICarDriverAssistanceListener {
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
    virtual void updateAccTimeGap(const int &gap);
    virtual void updateAccDrivingProgram(const int &program);
    virtual void v17();
    virtual void updateAwvSystem(const int &on);
    virtual void updateAwvWarning(const int &on);

    void sendAttribute(int id) __asm__("FUN_091512f0");
    const int &awvSystem() const { return m_awvSystem; }
    const int &awvWarning() const { return m_awvWarning; }

    char m_pad4[0xb0 - 4];
    SAccAvailable m_accAvailable;
    char m_padc0[0xcc - 0xc0];
    SAwvAvailable m_awvAvailable;
    int m_awvSystem;
    int m_awvWarning;
};

char *zeitLueckeRecord(int model) __asm__("FUN_091f3732");

class CCarDriverAssistanceCDEFHandler {
public:
    void processStatusZeitLuecke(int error) __asm__("FUN_0885baa8");

    char m_pad0[16];
    DSICarDriverAssistanceListener *m_listener;
    int m_pad20;
    int m_model;
    int m_pad28;
    int m_zeitLueckeReceived;
};

void CCarDriverAssistanceCDEFHandler::processStatusZeitLuecke(int error)
{
    CHBTrace trace(&traceZeitLuecke);
    if (error == 0) {
        m_zeitLueckeReceived = 1;
        if (m_listener) {
            SAccAvailable *acc = &m_listener->m_accAvailable;
            acc->system = propValue(zeitLueckeRecord(m_model) + 0x1d8) ? 2 : 0;
            acc->warning = propValue(zeitLueckeRecord(m_model) + 0x1ec) ? 2 : 0;
            acc->timeGap = propValue(zeitLueckeRecord(m_model) + 0x200);
            m_listener->sendAttribute(0xc000000a);
            trace.info(sZeitLueckeTimeGap, availabilityName(acc->system));
            trace.info(sZeitLueckeDrivingProgram, availabilityName(acc->warning));
            int gap;
            switch (propByte(zeitLueckeRecord(m_model) + 0x1a8)) {
            case 1:
                gap = 1;
                break;
            case 2:
                gap = 2;
                break;
            case 3:
                gap = 3;
                break;
            default:
                gap = 0;
                break;
            }
            m_listener->updateAccTimeGap(gap);
            trace.info(sZeitLueckeTimeGap, timeGapName(gap));
            int program;
            switch (propByte(zeitLueckeRecord(m_model) + 0x1c0)) {
            case 0:
                program = 0;
                break;
            case 1:
                program = 2;
                break;
            default:
                program = 1;
                break;
            }
            m_listener->updateAccDrivingProgram(program);
            trace.info(sZeitLueckeDrivingProgram, drivingProgramName(program));
            SAwvAvailable *awv = &m_listener->m_awvAvailable;
            awv->system = propValue(zeitLueckeRecord(m_model) + 0x228) ? 2 : 0;
            if (awv->system == 2 && propValue(zeitLueckeRecord(m_model) + 0x23c) == 0)
                awv->system = 1;
            awv->warning = propValue(zeitLueckeRecord(m_model) + 0x264) ? 2 : 0;
            if (awv->warning == 2 && propValue(zeitLueckeRecord(m_model) + 0x278) == 0)
                awv->warning = 1;
            m_listener->sendAttribute(0xc000000b);
            trace.info(sZeitLueckeSystem, availabilityName(awv->system));
            trace.info(sZeitLueckeWarning, availabilityName(awv->warning));
            int systemOn = propValue(zeitLueckeRecord(m_model) + 0x214) != 0;
            m_listener->updateAwvSystem(systemOn);
            trace.info(sZeitLueckeSystem, systemName(m_listener->awvSystem()));
            int warningOn = propValue(zeitLueckeRecord(m_model) + 0x250) != 0;
            m_listener->updateAwvWarning(warningOn);
            trace.info(sZeitLueckeWarning, warningName(m_listener->awvWarning()));
        }
    }
}
