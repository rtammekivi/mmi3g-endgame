/* cflags: -gcc=3.4 -Os -fdelayed-branch -fno-crossjumping -fno-exceptions -fno-rtti -fno-strict-aliasing -fno-rerun-cse-after-loop -Isrc/MMI3GApplication/hb */
/* asmtree-syms: _ZN8CHBTraceC1EPK12CHBTraceInfo=0x08079758 _ZN8CHBTraceD1Ev=0x0807970c _ZN16SAuxCapabilitiesC1ERKS_=0x091445c0 _ZN16SAuxCapabilitiesD1Ev=0x091445d4 */
#include "CHBTrace.h"

extern const CHBTraceInfo traceAuxCaps __asm__("d_09cfdb20");
extern const char msgAuxHeater[] __asm__("s_09669d38");
extern const char msgAuxVentilation[] __asm__("s_09669d6c");
extern const char msgOperationTime[] __asm__("s_09669da4");
extern const char msgTimer[] __asm__("s_09669ddc");

struct SBits;
int propByte(const void *element) __asm__("FUN_0809d03c");
const SBits *propBits(const void *element) __asm__("FUN_0809baa4");

struct SAuxCapabilities {
    SAuxCapabilities(const SAuxCapabilities &other);
    ~SAuxCapabilities();
    int auxHeater;
    int auxVentilation;
    int operationTime;
    int timer;
    int rest[3];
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
    virtual void updateAuxCapabilities(const SAuxCapabilities &caps);

    char m_pad4[0x168 - 4];
    SAuxCapabilities m_auxCapabilities;
};

class CCarClimateModel;

char *auxHeaterRecord(CCarClimateModel *model) __asm__("FUN_091e43da");

class CCarClimateBAPHandler {
public:
    void processAuxCapabilities() __asm__("FUN_0884c34c");
    int lookupState(unsigned char *which, unsigned char e) __asm__("FUN_0884a1c8");
    int dispatch(unsigned char *which, unsigned int idx, const SBits *bits, int e) __asm__("FUN_0884c288") __attribute__((pure));
    const char *stateName(int state) __asm__("FUN_0884a398") __attribute__((const));

    char m_pad0[16];
    DSICarClimateListener *m_listener;
    CCarClimateModel *m_model;
    char m_pad24[8];
    int m_auxReceived;
    unsigned char m_state;
    unsigned char m_auxState;
};

void CCarClimateBAPHandler::processAuxCapabilities()
{
    CHBTrace trace(&traceAuxCaps);
    char *record = auxHeaterRecord(m_model);
    if (m_auxReceived == 1 && m_listener) {
        SAuxCapabilities caps(m_listener->m_auxCapabilities);
        lookupState(&m_auxState, propByte(record + 0x1f0));
        caps.auxHeater = dispatch(&m_auxState, 24, propBits(record + 0x1ac), (unsigned char)propByte(record + 0x1f0));
        caps.auxVentilation = dispatch(&m_auxState, 26, propBits(record + 0x1ac), (unsigned char)propByte(record + 0x1f0));
        caps.operationTime = dispatch(&m_auxState, 25, propBits(record + 0x1ac), (unsigned char)propByte(record + 0x1f0));
        caps.timer = dispatch(&m_auxState, 29, propBits(record + 0x1ac), (unsigned char)propByte(record + 0x1f0));
        trace.info(msgAuxHeater, stateName(caps.auxHeater));
        trace.info(msgAuxVentilation, stateName(caps.auxVentilation));
        trace.info(msgOperationTime, stateName(caps.operationTime));
        trace.info(msgTimer, stateName(caps.timer));
        m_listener->updateAuxCapabilities(caps);
    }
}
