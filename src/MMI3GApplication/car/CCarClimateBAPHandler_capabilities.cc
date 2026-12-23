/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN14ACCapabilitiesC1ERKS_=0x091442c8 _ZN14ACCapabilitiesD1Ev=0x09144304 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceCapabilities __asm__("d_09cfdb98");
extern const char msgEcon[] __asm__("s_09669ff8");
extern const char msgAirCirculation[] __asm__("s_0966a018");
extern const char msgRearHandling[] __asm__("s_0966a044");
extern const char msgSolar[] __asm__("s_0966a06c");
extern const char msgSetupButton[] __asm__("s_0966a08c");
extern const char msgIndirectAirVentilation[] __asm__("s_0966a0b4");
extern const char msgMiddleExhaustion[] __asm__("s_0966a0e8");
extern const char msgSyncMode[] __asm__("s_0966a114");
extern const char msgFondUpDown[] __asm__("s_0966a138");
extern const char msgFondUp[] __asm__("s_0966a160");
extern const char msgFondUpMiddle[] __asm__("s_0966a184");
extern const char msgFondMiddle[] __asm__("s_0966a1b0");
extern const char msgFondMiddleDown[] __asm__("s_0966a1d8");
extern const char msgFondDown[] __asm__("s_0966a204");
extern const char msgFondAll[] __asm__("s_0966a228");

struct SBits;
int propByte(const void *element) __asm__("FUN_0809d03c");
const SBits *propBits(const void *element) __asm__("FUN_0809baa4");

struct ACCapabilities {
    ACCapabilities(const ACCapabilities &other);
    ~ACCapabilities();
    int econ;
    int airCirculation;
    int rearHandling;
    int solar;
    int setupButton;
    int indirectAirVentilation;
    int middleExhaustion;
    int syncMode;
    int present[8];
    int zone[10];
};

class DSICarClimateListener {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void updateACCapabilities(const ACCapabilities &caps);

    char m_pad4[120 - 4];
    ACCapabilities m_acCapabilities;
};

class CCarClimateModel;

char *climateRecord(CCarClimateModel *model) __asm__("FUN_091e43b4");

class CCarClimateBAPHandler {
public:
    void processCapabilities() __asm__("FUN_0884c93c");
    int lookupState(unsigned char *which, unsigned char e) __asm__("FUN_0884a1c8");
    int dispatch(unsigned char *which, unsigned int idx, const SBits *bits, int e) __asm__("FUN_0884c288");
    const char *stateName(int state) __asm__("FUN_0884a398") __attribute__((const));
    const char *fondName(int state) __asm__("FUN_0884a2c0") __attribute__((const));

    char m_pad0[16];
    DSICarClimateListener *m_listener;
    CCarClimateModel *m_model;
    char m_pad24[8];
    int m_auxReceived;
    unsigned char m_state;
    unsigned char m_auxState;
};

void CCarClimateBAPHandler::processCapabilities()
{
    CHBTrace trace(&traceCapabilities);
    char *record = climateRecord(m_model);
    ACCapabilities caps(m_listener->m_acCapabilities);
    int state = propByte(record + 0x1f0);
    lookupState(&m_state, state);
    {
        const SBits *bits = propBits(record + 0x1ac);
        unsigned char e = propByte(record + 0x1f0);
        caps.econ = dispatch(&m_state, 26, bits, e);
    }
    {
        const SBits *bits = propBits(record + 0x1ac);
        unsigned char e = propByte(record + 0x1f0);
        caps.airCirculation = dispatch(&m_state, 25, bits, e);
    }
    {
        const SBits *bits = propBits(record + 0x1ac);
        unsigned char e = propByte(record + 0x1f0);
        caps.rearHandling = dispatch(&m_state, 47, bits, e);
    }
    {
        const SBits *bits = propBits(record + 0x1ac);
        unsigned char e = propByte(record + 0x1f0);
        caps.solar = dispatch(&m_state, 27, bits, e);
    }
    caps.setupButton = 0;
    {
        const SBits *bits = propBits(record + 0x1ac);
        unsigned char e = propByte(record + 0x1f0);
        caps.indirectAirVentilation = dispatch(&m_state, 33, bits, e);
    }
    {
        const SBits *bits = propBits(record + 0x1ac);
        unsigned char e = propByte(record + 0x1f0);
        caps.middleExhaustion = dispatch(&m_state, 28, bits, e);
    }
    {
        const SBits *bits = propBits(record + 0x1ac);
        unsigned char e = propByte(record + 0x1f0);
        caps.syncMode = dispatch(&m_state, 29, bits, e);
    }
    int *zone = caps.zone;
    {
        const SBits *bits = propBits(record + 0x1ac);
        unsigned char e = propByte(record + 0x1f0);
        zone[8] = dispatch(&m_state, 50, bits, e);
        if (zone[8] && (propByte(record + 0x6a0) & 1))
            zone[8] = 1;
    }
    caps.present[0] = 1;
    caps.present[1] = 1;
    caps.present[2] = 1;
    caps.present[3] = 1;
    caps.present[4] = 1;
    caps.present[5] = 1;
    caps.present[6] = 1;
    caps.present[7] = 1;
    caps.zone[9] = 0;
    unsigned char v = propByte(record + 0x238);
    unsigned char w = propByte(record + 0x250);
    caps.zone[0] = 1;
    zone[1] = (v & 5) == 5 && (w & 5) == 5;
    zone[2] = (v & 1) && (w & 1);
    zone[3] = (v & 3) == 3 && (w & 3) == 3;
    zone[4] = (v >> 1 & 1) && (w >> 1 & 1);
    zone[5] = (v & 6) == 6 && (w & 6) == 6;
    zone[6] = (v >> 2 & 1) && (w >> 2 & 1);
    zone[7] = (v & 7) == 7 && (w & 7) == 7;
    trace.info(msgEcon, stateName(caps.econ));
    trace.info(msgAirCirculation, stateName(caps.airCirculation));
    trace.info(msgRearHandling, stateName(caps.rearHandling));
    trace.info(msgSolar, stateName(caps.solar));
    trace.info(msgSetupButton, stateName(caps.setupButton));
    trace.info(msgIndirectAirVentilation, stateName(caps.indirectAirVentilation));
    trace.info(msgMiddleExhaustion, stateName(caps.middleExhaustion));
    trace.info(msgSyncMode, stateName(caps.syncMode));
    trace.info(msgFondUpDown, fondName(zone[1]));
    trace.info(msgFondUp, fondName(zone[2]));
    trace.info(msgFondUpMiddle, fondName(zone[3]));
    trace.info(msgFondMiddle, fondName(zone[4]));
    trace.info(msgFondMiddleDown, fondName(zone[5]));
    trace.info(msgFondDown, fondName(zone[6]));
    trace.info(msgFondAll, fondName(zone[7]));
    m_listener->updateACCapabilities(caps);
}
