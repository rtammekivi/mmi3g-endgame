/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN17SSeatCapabilitiesC1ERKS_=0x09144720 _ZN17SSeatCapabilitiesD1Ev=0x09144734 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceSeatCaps __asm__("d_09cfdb38");
extern const char msgSeatCapabilities[] __asm__("s_09669ef0");

struct SBits;
int propByte(const void *element) __asm__("FUN_0809d03c");
const SBits *propBits(const void *element) __asm__("FUN_0809baa4");

struct SSeatCapabilities {
    SSeatCapabilities(const SSeatCapabilities &other);
    ~SSeatCapabilities();
    int heaterFront;
    int heaterRear;
    int ventilationFront;
    int ventilationRear;
};

class DSICarClimateListener {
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
    virtual void updateSeatCapabilities(const SSeatCapabilities &caps);

    char m_pad4[0x1a0 - 4];
    SSeatCapabilities m_seatCapabilities;
};

class CCarClimateModel;

char *climateRecord(CCarClimateModel *model) __asm__("FUN_091e43b4");

class CCarClimateBAPHandler {
public:
    void processSeatCapabilities() __asm__("FUN_0884c67c");
    int lookupState(unsigned char *which, unsigned char e) __asm__("FUN_0884a1c8");
    int dispatch(unsigned char *which, unsigned int idx, const SBits *bits, int e) __asm__("FUN_0884c288");
    const char *stateName(int state) __asm__("FUN_0884a398") __attribute__((const));

    char m_pad0[16];
    DSICarClimateListener *m_listener;
    CCarClimateModel *m_model;
    char m_pad24[8];
    int m_auxReceived;
    unsigned char m_state;
    unsigned char m_auxState;
};

void CCarClimateBAPHandler::processSeatCapabilities()
{
    CHBTrace trace(&traceSeatCaps);
    char *record = climateRecord(m_model);
    SSeatCapabilities caps(m_listener->m_seatCapabilities);
    int state = propByte(record + 0x1f0);
    lookupState(&m_state, state);
    {
        const SBits *bits = propBits(record + 0x1ac);
        unsigned char e = propByte(record + 0x1f0);
        caps.heaterFront = dispatch(&m_state, 39, bits, e);
    }
    caps.heaterRear = 0;
    {
        const SBits *bits = propBits(record + 0x1ac);
        unsigned char e = propByte(record + 0x1f0);
        caps.ventilationFront = dispatch(&m_state, 40, bits, e);
    }
    caps.ventilationRear = 0;
    trace.info(msgSeatCapabilities, stateName(caps.heaterFront), stateName(caps.heaterRear),
               stateName(caps.ventilationFront), stateName(caps.ventilationRear));
    m_listener->updateSeatCapabilities(caps);
}
